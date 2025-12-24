/**
  ******************************************************************************
  * @file    stsafea_mbedtls.c
  * @author  EMEA application teams
  * @version V0.0.2
  * @brief   implementation of mbedtls SE API.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT 2016 STMicroelectronics</center></h2>
  *
  * STSAFE DRIVER SOFTWARE LICENSE AGREEMENT (SLA0088)
  *
  * BY INSTALLING, COPYING, DOWNLOADING, ACCESSING OR OTHERWISE USING THIS SOFTWARE
  * OR ANY PART THEREOF (AND THE RELATED DOCUMENTATION) FROM STMICROELECTRONICS
  * INTERNATIONAL N.V, SWISS BRANCH AND/OR ITS AFFILIATED COMPANIES (STMICROELECTRONICS),
  * THE RECIPIENT, ON BEHALF OF HIMSELF OR HERSELF, OR ON BEHALF OF ANY ENTITY BY WHICH
  * SUCH RECIPIENT IS EMPLOYED AND/OR ENGAGED AGREES TO BE BOUND BY THIS SOFTWARE LICENSE
  * AGREEMENT.
  *
  * Under STMicroelectronics' intellectual property rights, the redistribution,
  * reproduction and use in source and binary forms of the software or any part thereof,
  * with or without modification, are permitted provided that the following conditions
  * are met:
  * 1.  Redistribution of source code (modified or not) must retain any copyright notice,
  *     this list of conditions and the disclaimer set forth below as items 10 and 11.
  * 2.  Redistributions in binary form, except as embedded into a microcontroller or
  *     microprocessor device or a software update for such device, must reproduce any
  *     copyright notice provided with the binary code, this list of conditions, and the
  *     disclaimer set forth below as items 10 and 11, in documentation and/or other
  *     materials provided with the distribution.
  * 3.  Neither the name of STMicroelectronics nor the names of other contributors to this
  *     software may be used to endorse or promote products derived from this software or
  *     part thereof without specific written permission.
  * 4.  This software or any part thereof, including modifications and/or derivative works
  *     of this software, must be used and execute solely and exclusively in combination
  *     with a secure microcontroller device from STSAFE family manufactured by or for
  *     STMicroelectronics.
  * 5.  No use, reproduction or redistribution of this software partially or totally may be
  *     done in any manner that would subject this software to any Open Source Terms.
  *     "Open Source Terms" shall mean any open source license which requires as part of
  *     distribution of software that the source code of such software is distributed
  *     therewith or otherwise made available, or open source license that substantially
  *     complies with the Open Source definition specified at www.opensource.org and any
  *     other comparable open source license such as for example GNU General Public
  *     License(GPL), Eclipse Public License (EPL), Apache Software License, BSD license
  *     or MIT license.
  * 6.  STMicroelectronics has no obligation to provide any maintenance, support or
  *     updates for the software.
  * 7.  The software is and will remain the exclusive property of STMicroelectronics and
  *     its licensors. The recipient will not take any action that jeopardizes
  *     STMicroelectronics and its licensors' proprietary rights or acquire any rights
  *     in the software, except the limited rights specified hereunder.
  * 8.  The recipient shall comply with all applicable laws and regulations affecting the
  *     use of the software or any part thereof including any applicable export control
  *     law or regulation.
  * 9.  Redistribution and use of this software or any part thereof other than as  permitted
  *     under this license is void and will automatically terminate your rights under this
  *     license.
  * 10. THIS SOFTWARE IS PROVIDED BY STMICROELECTRONICS AND CONTRIBUTORS "AS IS" AND ANY
  *     EXPRESS, IMPLIED OR STATUTORY WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
  *     WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NON-INFRINGEMENT
  *     OF THIRD PARTY INTELLECTUAL PROPERTY RIGHTS, WHICH ARE DISCLAIMED TO THE FULLEST
  *     EXTENT PERMITTED BY LAW. IN NO EVENT SHALL STMICROELECTRONICS OR CONTRIBUTORS BE
  *     LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
  *     DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
  *     LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
  *     THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
  *     NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF
  *     ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
  * 11. EXCEPT AS EXPRESSLY PERMITTED HEREUNDER, NO LICENSE OR OTHER RIGHTS, WHETHER EXPRESS
  *     OR IMPLIED, ARE GRANTED UNDER ANY PATENT OR OTHER INTELLECTUAL PROPERTY RIGHTS OF
  *     STMICROELECTRONICS OR ANY THIRD PARTY.
  ******************************************************************************
  */
#include "stsafea_mbedtls.h"
#include "stsafea_interface_conf.h"
#ifdef MCU_PLATFORM_INCLUDE
#include MCU_PLATFORM_INCLUDE
#endif /* MCU_PLATFORM_INCLUDE */

/*STSAFE Drivers*/
#include "stsafea_conf.h"
#include "stsafea_types.h"
#include "stsafea_core.h"
#include "stsafea_interface_conf.h"

static StSafeA_Handle_t   hStSafe;    /*<! STSAFE Handle */

/*size_t stsafea_get_bitlen( const void *ctx);*/
size_t stsafea_get_bitlen_1( const void *ctx);
int stsafea_sign_wrap(void *ctx, mbedtls_md_type_t md_alg,
                      const unsigned char *hash, size_t hash_len,
                      unsigned char *sig, size_t *sig_len,
                      int (*f_rng)(void *, unsigned char *, size_t),
                      void *p_rng );


/** Get key size in bits */
/*size_t stsafea_get_bitlen( const void *ctx)
{
	uint8_t id;
	
	if (SE_GetActiveKey(&id) != SE_OK)
		return 0;
	return (SE_GetKeySize(id));
}*/

int stsafea_can_do( mbedtls_pk_type_t type );

/** Tell if the context implements this type (e.g. ECKEY can do ECDSA) */
int stsafea_can_do( mbedtls_pk_type_t type )
{
	return (type == MBEDTLS_PK_ECKEY ||
            type == MBEDTLS_PK_ECDSA);
}

/** Make signature */

int stsafea_sign_wrap(void *ctx, mbedtls_md_type_t md_alg,
                      const unsigned char *hash, size_t hash_len,
                      unsigned char *sig, size_t *sig_len,
                      int (*f_rng)(void *, unsigned char *, size_t),
                      void *p_rng )
{
    int32_t ret = 0;
    uint8_t data_R[STSAFEA_XYRS_ECDSA_SHA256_LENGTH];
    uint8_t data_S[STSAFEA_XYRS_ECDSA_SHA256_LENGTH];
    
    
    uint8_t RSLength =256/8/*0*/;
    StSafeA_LVBuffer_t SignR, SignS;
        
#if (!STSAFEA_USE_OPTIMIZATION_SHARED_RAM)
    uint8_t data_SignR [STSAFEA_XYRS_ECDSA_SHA256_LENGTH];
    SignR.Length = STSAFEA_XYRS_ECDSA_SHA256_LENGTH;
    SignR.Data = data_SignR;
    uint8_t data_SignS [STSAFEA_XYRS_ECDSA_SHA256_LENGTH];
    SignS.Length = STSAFEA_XYRS_ECDSA_SHA256_LENGTH;
    SignS.Data = data_SignS;
#endif
        
    static uint8_t a_rx_tx_stsafea_data [STSAFEA_BUFFER_MAX_SIZE];

    if (StSafeA_Init(&hStSafe, a_rx_tx_stsafea_data) == STSAFEA_OK)
    {
      if (StSafeA_GenerateSignature(&hStSafe, STSAFEA_KEY_SLOT_0, hash, STSAFEA_SHA_256,
                                                     STSAFEA_XYRS_ECDSA_SHA256_LENGTH,
                                                     &SignR, &SignS, STSAFEA_MAC_NONE, STSAFEA_ENCRYPTION_NONE)!=STSAFEA_OK)
      {
         ret = MBEDTLS_ERR_ECP_HW_ACCEL_FAILED;
         goto error_exit;            
      } 
    }
    else /* StSafeA_Init */ 
    {
      ret = MBEDTLS_ERR_ECP_HW_ACCEL_FAILED;
      goto error_exit;
    }
    
    /* Format signature part as original code, i.e ecdsa_signature_to_asn1() */
    mbedtls_mpi R;
    mbedtls_mpi S;
    
    mbedtls_mpi_init(&R);
    mbedtls_mpi_init(&S);
        
    memcpy(data_R,&SignR,SignR.Length);
    memcpy(data_S,&SignS,SignS.Length);

    ret = mbedtls_mpi_read_binary(&R, SignR.Data, RSLength);
    ret += mbedtls_mpi_read_binary(&S, SignR.Data, RSLength);

    if (0 == ret)
    {
            unsigned char buf[MBEDTLS_ECDSA_MAX_LEN];
            unsigned char *p = &buf[MBEDTLS_ECDSA_MAX_LEN-1];
            *sig_len = 0;

            MBEDTLS_ASN1_CHK_ADD(*sig_len, mbedtls_asn1_write_mpi(&p, buf, &S));
            MBEDTLS_ASN1_CHK_ADD(*sig_len, mbedtls_asn1_write_mpi(&p, buf, &R));

            MBEDTLS_ASN1_CHK_ADD(*sig_len, mbedtls_asn1_write_len(&p, buf, *sig_len));
            MBEDTLS_ASN1_CHK_ADD(*sig_len, mbedtls_asn1_write_tag(&p, buf,
                                                                                                                            MBEDTLS_ASN1_CONSTRUCTED | MBEDTLS_ASN1_SEQUENCE));

            (void)memcpy(sig, p, *sig_len);
            /* All is correct, return with 0 */
            ret = 0;
    }
    mbedtls_mpi_free(&S);
    mbedtls_mpi_free(&R);
    
error_exit:
	return ret;
}

static const mbedtls_pk_info_t mbedtls_ec_stsafe_info = {
    MBEDTLS_PK_ECKEY,
    "EC-STSAFE-A110",
    NULL,
    stsafea_can_do,
#if defined(MBEDTLS_ECDSA_C)
    NULL,
    stsafea_sign_wrap,
#if defined(MBEDTLS_ECP_RESTARTABLE)
    NULL,
    NULL,
#endif
#else /* MBEDTLS_ECDSA_C */
    NULL,
    NULL,
#endif /* MBEDTLS_ECDSA_C */
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
#if defined(MBEDTLS_ECDSA_C) && defined(MBEDTLS_ECP_RESTARTABLE)
    NULL,
    NULL,
#endif
    NULL,
};

const mbedtls_pk_info_t *SE_GetMbedPK_ECKEYInfo()
{
	return &mbedtls_ec_stsafe_info;
}

/* C for Country code in 2 bytes */
/* O for Organization UTF8-STRING */
/* CN for Common Name UTF8-STRING */

int32_t SE_GenerateCSRFromActiveCertificate(uint8_t *raw_cert, size_t cert_size, uint8_t *serial, char *C, char *O, char *CN, uint8_t *csr_buf, size_t *csr_size)
{
#if defined(MBEDTLS_X509_CSR_WRITE_C) && defined(MBEDTLS_X509_CRT_WRITE_C)
  mbedtls_x509write_csr csr;
  mbedtls_x509_crt      certificate;
  char subject[200];
  int32_t ret;
  
  snprintf(subject, 200, "C=%s,O=%s,CN=%s-%02x%02x%02x%02x%02x%02x%02x%02x%02x", C, O, CN,serial[0],serial[1],serial[2],serial[3],serial[4],serial[5],serial[6],serial[7],serial[8]);
#ifdef DEBUG_LEVEl_2
  printf("\n\rSubject of CSR = %s\n\r", subject);  
#endif  
  
  mbedtls_x509_crt_init(&certificate);
  ret = mbedtls_x509_crt_parse(&certificate, raw_cert, cert_size);

  /* creating CSR */
  mbedtls_x509write_csr_init(&csr);

  ret = mbedtls_x509write_csr_set_subject_name(&csr, subject); 
  mbedtls_x509write_csr_set_md_alg(&csr, certificate.sig_md);
  mbedtls_x509write_csr_set_key(&csr, &certificate.pk); 

	/* redirect signature to STSAFE */
  mbedtls_pk_info_t* saved_pk_info = (mbedtls_pk_info_t*)csr.key->pk_info;
  csr.key->pk_info = SE_GetMbedPK_ECKEYInfo(); /* There Generation of signature with STSAFE-A110 */ 

  ret = mbedtls_x509write_csr_pem(&csr, csr_buf, *csr_size, NULL, NULL);    
            
  csr.key->pk_info = saved_pk_info;

  /* clean up before leaving */
  mbedtls_x509_crt_free(&certificate);
  mbedtls_x509write_csr_free(&csr);      
 if (ret == 0)
 {   
#ifdef HAL_UART_MODULE_ENABLED  
   printf("\n\rGeneration of CSR : OK");  
#endif  
  return 0;
 }
#endif
  return /*SE_COMMAND_ERROR*/1;
}


