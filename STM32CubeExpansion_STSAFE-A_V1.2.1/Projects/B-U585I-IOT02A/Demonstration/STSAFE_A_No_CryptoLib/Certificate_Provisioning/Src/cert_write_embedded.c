/*
 *  Certificate generation and signing
 *
 *  Copyright The Mbed TLS Contributors
 *  SPDX-License-Identifier: Apache-2.0
 *
 *  Licensed under the Apache License, Version 2.0 (the "License"); you may
 *  not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *  http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS, WITHOUT
 *  WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#if !defined(MBEDTLS_CONFIG_FILE)
#include "mbedtls/config.h"
#else
#include MBEDTLS_CONFIG_FILE
#endif

#include "stm32u5xx_hal.h"

#include "certificate_provisioning.h"
#include "cert_write_embedded.h"
#include "stsafea_mbedtls.h"
#include "mbedtls/ecdsa.h"
#include "mbedtls/x509_crt.h"
#include "mbedtls/sha256.h"
#include "mbedtls/x509_csr.h"
#include "mbedtls/entropy.h"
#include "mbedtls/ctr_drbg.h"
#include "mbedtls/md.h"
#include "mbedtls/error.h"

#if defined(MBEDTLS_PLATFORM_C)
#include "mbedtls/platform.h"
#else
#include <stdio.h>
#include <stdlib.h>
#define mbedtls_printf          printf
#define mbedtls_exit            exit
#endif /* MBEDTLS_PLATFORM_C */

//extern uint8_t idx;
    
#define ROOT_CA_PRIVATE_KEY_PEM                                               \
        "-----BEGIN EC PARAMETERS-----\n"                                     \
        "BggqhkjOPQMBBw==\n"                                                  \
        "-----END EC PARAMETERS-----\n"                                       \
        "-----BEGIN EC PRIVATE KEY-----\n"                                    \
        "MHcCAQEEIEGuwVaJoz64IXRLEJC8KSLQDHVnIZ1fOM2FWdmh7aROoAoGCCqGSM49\n"  \
        "AwEHoUQDQgAEbtgwbRW0Zg1cKePRIVaxzpAxAJ/cHXc6lbeE6Lr++0tLi6/kIKwV\n"  \
        "I9zXtNDqZNRzYau1qITAEfUzddLeqXn70g==\n"                              \
        "-----END EC PRIVATE KEY-----\n"

#define STS_CHK(ret, f)                     if ((ret) == 0) { (ret) = (f); }
          
/* For leaf certificate generation */     

#define DFL_ISSUER_CRT          "C=FR, ST=Some-State, O=STMicroelectronics, CN=TEST_CA"
#define DFL_REQUEST_FILE        ""
#define DFL_SUBJECT_KEY         "subject.key"
#define DFL_ISSUER_KEY          "ca.key"
#define DFL_SUBJECT_PWD         ""
#define DFL_ISSUER_PWD          ""
#define DFL_OUTPUT_FILENAME     "leaf_cert.crt"
#define DFL_SUBJECT_NAME        "CN=spl2-,O=STMicroelectronics,C=FR"
#define DFL_ISSUER_NAME         "C=FR, ST=Some-State, O=STMicroelectronics, CN=TEST_CA"
#define DFL_NOT_BEFORE          "20210101000000"
#define DFL_NOT_AFTER           "20501231235959"
#define DFL_SERIAL              ""
#define DFL_SELFSIGN            0
#define DFL_IS_CA               0
#define DFL_MAX_PATHLEN         -1
#define DFL_KEY_USAGE           0
#define DFL_NS_CERT_TYPE        0
#define DFL_VERSION             3
#define DFL_AUTH_IDENT          0
#define DFL_SUBJ_IDENT          0
#define DFL_CONSTRAINTS         0
#define DFL_DIGEST              MBEDTLS_MD_SHA256
          
/*
 * global options */
 
struct options
{
    const char *issuer_crt;     /* filename of the issuer certificate   */
    const char *request_file;   /* filename of the certificate request  */
    const char *subject_key;    /* filename of the subject key file     */
    const char *issuer_key;     /* filename of the issuer key file      */
    const char *subject_pwd;    /* password for the subject key file    */
    const char *issuer_pwd;     /* password for the issuer key file     */
    const char *output_file;    /* where to store the constructed CRT   */
    const char *subject_name;   /* subject name for certificate         */
    const char *issuer_name;    /* issuer name for certificate          */
    const char *not_before;     /* validity period not before           */
    const char *not_after;      /* validity period not after            */
    char *serial;               /* serial number string                 */
    int selfsign;               /* selfsign the certificate             */
    int is_ca;                  /* is a CA certificate                  */
    int max_pathlen;            /* maximum CA path length               */
    int authority_identifier;   /* add authority identifier to CRT      */
    int subject_identifier;     /* add subject identifier to CRT        */
    int basic_constraints;      /* add basic constraints ext to CRT     */
    int version;                /* CRT version                          */
    mbedtls_md_type_t md;       /* Hash used for signing                */
    unsigned char key_usage;    /* key usage flags                      */
    unsigned char ns_cert_type; /* NS cert type                         */
} opt;

int convert_pem_to_der( const unsigned char *input, size_t ilen,
                        unsigned char *output, size_t *olen );


int write_certificate( mbedtls_x509write_cert *crt, const char *output_file,
                       int (*f_rng)(void *, unsigned char *, size_t),
                       void *p_rng, unsigned char *cert_der, uint16_t *cert_der_length )
{
    int ret;    
    unsigned char output_buf[1024];
    mbedtls_x509_crt crt_parsed;    
    mbedtls_x509_crt_init(&crt_parsed);        
    unsigned char buf[1024];    
    unsigned char buf_der[1024];    
    memset( buf_der, 0xFF, 1024 );    
    size_t length_der=1024;
   
    if( ( ret = mbedtls_x509write_crt_pem( crt, output_buf, 1024,
                                           f_rng, p_rng ) ) < 0 )
    return( ret );    
    
#ifdef HAL_UART_MODULE_ENABLED        
    printf("\n\rGenerated leaf certificate file as pem format : OK\n\r");
    printf("\n\r%s\n\n",output_buf);   
#endif /* HAL_UART_MODULE_ENABLED */
    
    if( ( ret = convert_pem_to_der( output_buf, 1024, buf_der, &length_der ) ) != 0 )
    {
#ifdef DEBUG_LEVEl_2              
       printf( "\n\rfailed\n  !  convert_pem_to_der \n\n");       
#endif /* #ifdef DEBUG_LEVEl_2 */        
    }
    
    *cert_der_length = (uint16_t) length_der;
    
    /* Now parse pem file */
    
    output_buf[sizeof(output_buf) - 1] = '\0';
    
    ret = mbedtls_x509_crt_parse(&crt_parsed, output_buf, sizeof(output_buf));
        
    if( ret == 0 )
    {
      ret = mbedtls_x509_crt_info((char *) buf, sizeof( buf ) - 1, "", &crt_parsed); 

#ifdef HAL_UART_MODULE_ENABLED      
      printf( "\n\r\n\rInformations extracted from PEM certificate :\n\r%s\n", buf );      
#endif 
      
    }
#ifdef DEBUG_LEVEl_2           
    else
    {
      printf( "\n\rProblem parsing cert pem file");
    }
#endif /* DEBUG_LEVEl_2 */
    
#ifdef HAL_UART_MODULE_ENABLED   

    printf( "\n\rConvert to DER" );
    printf( "\n\rLength of DER certificate : %d",*cert_der_length);
    printf( "\n\rDER certificate contents :");    
    
    /* Print the Leaf cerificate */
                   
    uint8_t nb_char=0;    
    

    printf("\n\r\n\r");
          
    for (uint16_t i=0; i<*cert_der_length; i++)
    {
       printf("%02X",buf_der[i]);
       nb_char++;
          
       if (nb_char==20)
       {
         nb_char=0;         
         printf("\n\r");
       }
    }
    
    printf("\n\r");
    
#endif /* HAL_UART_MODULE_ENABLED */

    ret = mbedtls_x509_crt_parse_der(&crt_parsed, buf_der, sizeof(buf_der));
    
    
    if( ret == 0 )
    {
      ret = mbedtls_x509_crt_info((char *) buf, sizeof( buf ) - 1, "", &crt_parsed); 
      
#ifdef DEBUG_LEVEl_2      
      printf( "\n\r\n\rInformations extracted from generated DER certificate :\n\r%s\n\r", buf );       
#endif /* DEBUG_LEVEl_2 */       
      
    }
#ifdef HAL_UART_MODULE_ENABLED    
    else
    {
      printf( "\n\rProblem parsing DER");
    }
#endif
    
    memcpy(&cert_der[0],&buf_der[0],*cert_der_length);
    
    mbedtls_x509_crt_free(&crt_parsed);    
    
    return( 0 ); /* Write is OK */ 
}   
int32_t GenerateLeafCertificateUsingCA(StSafeA_Handle_t* handle, mbedtls_ecdsa_context* ctx, uint8_t *csr_buf, size_t *csr_size, uint8_t *se_serial,unsigned char *cert_der, uint16_t *cert_der_length)
{
  
  /* Init local variables for certificate generation  */ 
  int32_t StatusCode = 0;
  int ret = 1;  
  mbedtls_x509_crt issuer_crt;
  mbedtls_pk_context loaded_issuer_key, loaded_subject_key;
  mbedtls_pk_context *issuer_key = &loaded_issuer_key,
  *subject_key = &loaded_subject_key;
  const char *ca_key_file[] = { ROOT_CA_PRIVATE_KEY_PEM,};
  char buf[1024];  
  int i;
  char sn[200];  

#if defined(MBEDTLS_X509_CSR_PARSE_C)
  char subject_name[256];
  mbedtls_x509_csr csr;
#endif
  mbedtls_x509write_cert crt;
  mbedtls_mpi serial;
  mbedtls_entropy_context entropy;
  mbedtls_ctr_drbg_context ctr_drbg;
  const char *pers = "crt example app";      
      /*
     * Set to sane values
     */
  mbedtls_x509write_crt_init( &crt );
  mbedtls_pk_init( &loaded_issuer_key );
  mbedtls_pk_init( &loaded_subject_key );
  mbedtls_mpi_init( &serial );
  mbedtls_ctr_drbg_init( &ctr_drbg );
  mbedtls_entropy_init( &entropy );
#if defined(MBEDTLS_X509_CSR_PARSE_C)
  mbedtls_x509_csr_init( &csr );
#endif
  mbedtls_x509_crt_init( &issuer_crt );
  memset( buf, 0, 1024 );

  opt.issuer_crt          = DFL_ISSUER_CRT;
  opt.request_file        = DFL_REQUEST_FILE;
  opt.subject_key         = DFL_SUBJECT_KEY;
  opt.issuer_key          = DFL_ISSUER_KEY;
  opt.subject_pwd         = DFL_SUBJECT_PWD;
  opt.issuer_pwd          = DFL_ISSUER_PWD;
  opt.output_file         = DFL_OUTPUT_FILENAME;
  opt.subject_name        = DFL_SUBJECT_NAME;
  opt.issuer_name         = DFL_ISSUER_NAME;
  opt.not_before          = DFL_NOT_BEFORE;
  opt.not_after           = DFL_NOT_AFTER;
  opt.serial              = DFL_SERIAL;
  opt.selfsign            = DFL_SELFSIGN;
  opt.is_ca               = DFL_IS_CA;
  opt.max_pathlen         = DFL_MAX_PATHLEN;
  opt.key_usage           = DFL_KEY_USAGE;
  opt.ns_cert_type        = DFL_NS_CERT_TYPE;
  opt.version             = DFL_VERSION - 1;
  opt.md                  = DFL_DIGEST;
  opt.subject_identifier   = DFL_SUBJ_IDENT;
  opt.authority_identifier = DFL_AUTH_IDENT; 
  opt.basic_constraints    = DFL_CONSTRAINTS;

#ifdef HAL_UART_MODULE_ENABLED        
  printf("\n\r\n\rGenerate new leaf certificate using CA private key and CSR file ..\n\r");
#endif /* HAL_UART_MODULE_ENABLED */   
  
  /*
  * 0. Seed the PRNG
  */
  fflush( stdout );

  if( ( ret = mbedtls_ctr_drbg_seed( &ctr_drbg, mbedtls_entropy_func, &entropy,
                               (const unsigned char *) pers,
                               strlen( pers ) ) ) != 0 )
  {
#ifdef DEBUG_LEVEl_2           
    mbedtls_strerror( ret, buf, 1024 );
     printf("\n\r failed\n  !  mbedtls_ctr_drbg_seed returned %d - %s\n",
                        ret, buf );
#endif     
     goto exit;
  }

  /* Get serial number */ 
  
  /* Parse serial to MPI */
    
#ifdef DEBUG_LEVEl_2             
  printf("\n\r\n\rReading serial number...");
#endif  
  
  snprintf(sn, 200, "%02x%02x%02x%02x%02x%02x%02x%02x%02x",se_serial[0],se_serial[1],se_serial[2],se_serial[3],se_serial[4],se_serial[5],se_serial[6],se_serial[7],se_serial[8]);

  if( ( ret = mbedtls_mpi_read_string( &serial, 16, sn ) ) != 0 )
  {
#ifdef DEBUG_LEVEl_2                 
     mbedtls_strerror( ret, buf, 1024 );
     printf("\n\rfailed\n  !  mbedtls_mpi_read_string "
                     "returned -0x%04x - %s\n\n", (unsigned int) -ret, buf );
#endif     
     goto exit;
  }
  
  /* We parse CA certificate and CSR to get values */
  
#if defined(MBEDTLS_X509_CSR_PARSE_C)
  /* Parse certificate request */

  
  /*
  * 1.0.b. Load the CSR
  */
  /* Loading the certificate request ... */
     
  /*
   * Parse a CSR, allowing for PEM or raw DER encoding
   */  
  
  csr_buf[*csr_size - 1] = '\0';

  if( ( ret = mbedtls_x509_csr_parse( &csr,csr_buf,*csr_size ) ) != 0 )
  {
#ifdef DEBUG_LEVEl_2                     
     mbedtls_strerror( ret, buf, 1024 );
     printf("\n\rfailed\n  !  mbedtls_x509_csr_parse_file "
                     "returned -0x%04x - %s\n\n", (unsigned int) -ret, buf );
#endif     
     goto exit;
  }
     
  ret = mbedtls_x509_dn_gets( subject_name, sizeof(subject_name),
                                             &csr.subject );
  if( ret < 0 )
  {
#ifdef DEBUG_LEVEl_2                     
     mbedtls_strerror( ret, buf, 1024 );
     printf("\n\rfailed\n  !  mbedtls_x509_dn_gets "
                     "returned -0x%04x - %s\n\n", (unsigned int) -ret, buf );
#endif     
     goto exit;
  }

  opt.subject_name = subject_name;
  subject_key = &csr.pk;
  
#ifdef DEBUG_LEVEl_2                 
  printf("\n\rCSR reading ok and extracted subject_name=%s\n",subject_name);
#endif  
   
#endif /* MBEDTLS_X509_CSR_PARSE_C */
  
  /* Parse key file */ 
  /*
  * 1.1. Load the keys
  */
  /* Loading the subject key ...*/
  
  ret=0;
  
  for (i = 0; i < sizeof(ca_key_file) / sizeof(ca_key_file[0]) && ret == 0; i++)
  {
     mbedtls_pk_init(&loaded_issuer_key);

     ret = mbedtls_pk_parse_key(&loaded_issuer_key, (const unsigned char *)ca_key_file[i],
                                   strlen(ca_key_file[i]) + 1, NULL, 0);
      
     if (ret == MBEDTLS_ERR_PLATFORM_FEATURE_UNSUPPORTED)
     {
        /* Do not consider this as a failure */
#ifdef DEBUG_LEVEl_2                        
        printf("\n\rFeature unsupported\n");
#endif        
        ret = 0;
        continue;
     }
     else if (ret != 0)
     {
#ifdef DEBUG_LEVEl_2                 
        printf("\n\rmbedtls_pk_parse_key()");
#endif        
        goto exit;
     }
  }
  
  if( opt.selfsign )
  {
     opt.subject_name = opt.issuer_name;
     subject_key = issuer_key;
  }
  
#ifdef DEBUG_LEVEl_2                   
  printf("\n\rSet CA key inside certificate : ok\n");
#endif  

  mbedtls_x509write_crt_set_subject_key( &crt, subject_key );
  mbedtls_x509write_crt_set_issuer_key( &crt, issuer_key );
  
/*
  * 1.0. Check the names for validity
  */
  if( ( ret = mbedtls_x509write_crt_set_subject_name( &crt, opt.subject_name ) ) != 0 )
  {

#ifdef DEBUG_LEVEl_2                 
    mbedtls_strerror( ret, buf, 1024 );
     printf("\n\rfailed\n  !  mbedtls_x509write_crt_set_subject_name "
                      "returned -0x%04x - %s\n\n", (unsigned int) -ret, buf );
#endif     
     goto exit;
  }

  if( ( ret = mbedtls_x509write_crt_set_issuer_name( &crt, opt.issuer_name ) ) != 0 )
  {
#ifdef DEBUG_LEVEl_2                     
     mbedtls_strerror( ret, buf, 1024 );
     printf("\n\rfailed\n  !  mbedtls_x509write_crt_set_issuer_name "
                      "returned -0x%04x - %s\n\n", (unsigned int) -ret, buf );
#endif     
    goto exit;
  }
  
  mbedtls_x509write_crt_set_version( &crt, opt.version );
  mbedtls_x509write_crt_set_md_alg( &crt, opt.md );

  ret = mbedtls_x509write_crt_set_serial( &crt, &serial );
  
  if( ret != 0 )
  {
#ifdef DEBUG_LEVEl_2                     
     mbedtls_strerror( ret, buf, 1024 );
     printf("\n\rfailed\n  !  mbedtls_x509write_crt_set_serial "
                      "returned -0x%04x - %s\n\n", (unsigned int) -ret, buf );
#endif     
     goto exit;
  }

  ret = mbedtls_x509write_crt_set_validity( &crt, opt.not_before, opt.not_after );
  if( ret != 0 )
  {
#ifdef DEBUG_LEVEl_2                 
    mbedtls_strerror( ret, buf, 1024 );
     printf("\n\rfailed\n  !  mbedtls_x509write_crt_set_validity "
                     "returned -0x%04x - %s\n\n", (unsigned int) -ret, buf );
#endif     
     goto exit;
  }

  if( opt.version == MBEDTLS_X509_CRT_VERSION_3 &&
      opt.basic_constraints != 0 )
  {
#ifdef DEBUG_LEVEl_2                     
    printf("\n\r . Adding the Basic Constraints extension ..." );
#endif    

     ret = mbedtls_x509write_crt_set_basic_constraints( &crt, opt.is_ca,
                                                           opt.max_pathlen );
     if( ret != 0 )
     {
#ifdef DEBUG_LEVEl_2                     
        mbedtls_strerror( ret, buf, 1024 );
        printf("\n\rfailed\n  !  x509write_crt_set_basic_contraints "
                         "returned -0x%04x - %s\n\n", (unsigned int) -ret, buf );
#endif       
        goto exit;
     }

  }

#if defined(MBEDTLS_SHA1_C)
  if( opt.version == MBEDTLS_X509_CRT_VERSION_3 &&
      opt.subject_identifier != 0 )
  {
#ifdef DEBUG_LEVEl_2                         
     printf("\n\rok" );    
     printf("\n\r . Adding the Subject Key Identifier ..." );     
     fflush( stdout );
#endif /* DEBUG_LEVEl_2 */      
     
     ret = mbedtls_x509write_crt_set_subject_key_identifier( &crt );
     if( ret != 0 )
     {
#ifdef DEBUG_LEVEl_2                         
        mbedtls_strerror( ret, buf, 1024 );
        printf("\n\rfailed\n  !  mbedtls_x509write_crt_set_subject"
                        "_key_identifier returned -0x%04x - %s\n\n",
                        (unsigned int) -ret, buf );
#endif        
        goto exit;
     }

  }

  if( opt.version == MBEDTLS_X509_CRT_VERSION_3 &&
      opt.authority_identifier != 0 )
  {
#ifdef DEBUG_LEVEl_2                              
     printf("\n\r . Adding the Authority Key Identifier ..." );
#endif

     ret = mbedtls_x509write_crt_set_authority_key_identifier( &crt );
     if( ret != 0 )
     {
#ifdef DEBUG_LEVEl_2                                
        mbedtls_strerror( ret, buf, 1024 );
        printf("\n\rfailed\n  !  mbedtls_x509write_crt_set_authority_"
                          "key_identifier returned -0x%04x - %s\n\n",
                          (unsigned int) -ret, buf );
#endif        
        goto exit;
      }

  }
#endif /* MBEDTLS_SHA1_C */

  if( opt.version == MBEDTLS_X509_CRT_VERSION_3 &&
      opt.key_usage != 0 )
  {
#ifdef DEBUG_LEVEl_2                                      
     printf("\n\r . Adding the Key Usage extension ..." );
#endif

     ret = mbedtls_x509write_crt_set_key_usage( &crt, opt.key_usage );
     
     if( ret != 0 )
     {
#ifdef DEBUG_LEVEl_2                                             
        mbedtls_strerror( ret, buf, 1024 );
        printf("\n\rfailed\n  !  mbedtls_x509write_crt_set_key_usage "
                        "returned -0x%04x - %s\n\n", (unsigned int) -ret, buf );
#endif        
        goto exit;
     }

  }

  if( opt.version == MBEDTLS_X509_CRT_VERSION_3 &&
      opt.ns_cert_type != 0 )
  {
#ifdef DEBUG_LEVEl_2                                                  
     printf("\n\r . Adding the NS Cert Type extension ..." );  
#endif     

     ret = mbedtls_x509write_crt_set_ns_cert_type( &crt, opt.ns_cert_type );
     if( ret != 0 )
      {
#ifdef DEBUG_LEVEl_2                                                  
         mbedtls_strerror( ret, buf, 1024 );
         printf("\n\rfailed\n  !  mbedtls_x509write_crt_set_ns_cert_type "
                         "returned -0x%04x - %s\n\n", (unsigned int) -ret, buf );
#endif         
         goto exit;
      }

  }
  
  /*
  * 1.2. Writing the certificate
  */

  if( ( ret = write_certificate( &crt, opt.output_file,
                                   mbedtls_ctr_drbg_random, &ctr_drbg, cert_der, cert_der_length) ) != 0 )
  {
#ifdef DEBUG_LEVEl_2                                                       
     mbedtls_strerror( ret, buf, 1024 );
     printf("\n\rfailed\n  !  write_certificate -0x%04x - %s\n\n",
                      (unsigned int) -ret, buf );
#endif     
     goto exit;
  }
  
exit:
#if defined(MBEDTLS_X509_CSR_PARSE_C)
  mbedtls_x509_csr_free( &csr );
#endif /* MBEDTLS_X509_CSR_PARSE_C */
  mbedtls_x509_crt_free( &issuer_crt );
  mbedtls_x509write_crt_free( &crt );
  mbedtls_pk_free( &loaded_subject_key );
  mbedtls_pk_free( &loaded_issuer_key );
  mbedtls_mpi_free( &serial );
  mbedtls_ctr_drbg_free( &ctr_drbg );
  mbedtls_entropy_free( &entropy );
  
  return (StatusCode);
}    

