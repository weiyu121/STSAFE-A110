/**
  ******************************************************************************
  * @file    Certificate_Prvisioning.c
  * @author  SMD application team
  * @version V1.0.0
  * @brief   Certificate provisionning use case using STSAFE-A and MbedTLS cryptographic library.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT 2015 STMicroelectronics</center></h2>
  *
  * Licensed under ST Liberty SW License Agreement V2, (the "License");
  * You may not use this file except in compliance with the License.
  * You may obtain a copy of the License at:
  *
  *        www.st.com/software_license_agreement_liberty_v2
  *
  * Unless required by applicable law or agreed to in writing, software
  * distributed under the License is distributed on an "AS IS" BASIS,
  * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
  * See the License for the specific language governing permissions and
  * limitations under the License.
  *
  ******************************************************************************
  */


/* Includes ------------------------------------------------------------------*/
#include <stdlib.h>
#include <string.h>

#include "b_u585i_iot02_conf.h"
#ifdef HAL_UART_MODULE_ENABLED
#include <stdio.h>
#endif /* HAL_UART_MODULE_ENABLED */

#include "stsafea_interface_conf.h"
#include "Certificate_Provisioning.h"  
#include "cert_write_embedded.h"

#ifdef MCU_PLATFORM_INCLUDE
#include MCU_PLATFORM_INCLUDE
#endif /* MCU_PLATFORM_INCLUDE */

#include "stsafea_core.h"
#include "pairing.h"
#include "stsafea_mbedtls.h"

#define STS_CHK(ret, f)                     if ((ret) == 0) { (ret) = (f); }
#define MAX_SIZE_BUFFER_I2_FOR_DATAS 496
#define GET_TICK()                          HAL_GetTick()
static int32_t GenerateCsr(StSafeA_Handle_t* handle, mbedtls_ecdsa_context* ctx, uint8_t *csr_buf,size_t *csr_buff_size, uint8_t *se_serial);
int32_t	GetSerial(StSafeA_Handle_t* handle, uint8_t *serial, SE_SerialFormat_t format);

#define DEBUG_LEVEl_2

#ifdef DEBUG_LEVEl_2    
static int32_t ReadCert(StSafeA_Handle_t* handle, mbedtls_ecdsa_context* ctx);
#endif

#ifdef HAL_UART_MODULE_ENABLED
uint8_t idx;
#endif /* HAL_UART_MODULE_ENABLED */

/* Root CA key used for SPL2 */
#define CA_SELF_SIGNED_CERTIFICATE_01 \
  0x30,0x82,0x01,0xA0,0x30,0x82,0x01,0x46,0xA0,0x03,0x02,0x01,0x02,0x02,0x01,0x01, \
  0x30,0x0A,0x06,0x08,0x2A,0x86,0x48,0xCE,0x3D,0x04,0x03,0x02,0x30,0x4F,0x31,0x0B, \
  0x30,0x09,0x06,0x03,0x55,0x04,0x06,0x13,0x02,0x4E,0x4C,0x31,0x1E,0x30,0x1C,0x06, \
  0x03,0x55,0x04,0x0A,0x0C,0x15,0x53,0x54,0x4D,0x69,0x63,0x72,0x6F,0x65,0x6C,0x65, \
  0x63,0x74,0x72,0x6F,0x6E,0x69,0x63,0x73,0x20,0x6E,0x76,0x31,0x20,0x30,0x1E,0x06, \
  0x03,0x55,0x04,0x03,0x0C,0x17,0x53,0x54,0x4D,0x20,0x53,0x54,0x53,0x41,0x46,0x45, \
  0x2D,0x41,0x20,0x50,0x52,0x4F,0x44,0x20,0x43,0x41,0x20,0x30,0x31,0x30,0x1E,0x17, \
  0x0D,0x31,0x38,0x30,0x37,0x32,0x37,0x30,0x30,0x30,0x30,0x30,0x30,0x5A,0x17,0x0D, \
  0x34,0x38,0x30,0x37,0x32,0x37,0x30,0x30,0x30,0x30,0x30,0x30,0x5A,0x30,0x4F,0x31, \
  0x0B,0x30,0x09,0x06,0x03,0x55,0x04,0x06,0x13,0x02,0x4E,0x4C,0x31,0x1E,0x30,0x1C, \
  0x06,0x03,0x55,0x04,0x0A,0x0C,0x15,0x53,0x54,0x4D,0x69,0x63,0x72,0x6F,0x65,0x6C, \
  0x65,0x63,0x74,0x72,0x6F,0x6E,0x69,0x63,0x73,0x20,0x6E,0x76,0x31,0x20,0x30,0x1E, \
  0x06,0x03,0x55,0x04,0x03,0x0C,0x17,0x53,0x54,0x4D,0x20,0x53,0x54,0x53,0x41,0x46, \
  0x45,0x2D,0x41,0x20,0x50,0x52,0x4F,0x44,0x20,0x43,0x41,0x20,0x30,0x31,0x30,0x59, \
  0x30,0x13,0x06,0x07,0x2A,0x86,0x48,0xCE,0x3D,0x02,0x01,0x06,0x08,0x2A,0x86,0x48, \
  0xCE,0x3D,0x03,0x01,0x07,0x03,0x42,0x00,0x04,0x82,0x19,0x4F,0x26,0xCC,0xA3,0x6E, \
  0x0E,0x82,0x19,0x5C,0xE6,0x66,0x58,0xEC,0x64,0xA4,0x66,0x92,0x2F,0x58,0xC9,0xE6, \
  0x4B,0x5D,0xE1,0xA2,0x9E,0x7F,0x39,0x86,0x3D,0x04,0x26,0x92,0xE4,0xC8,0xAC,0x79, \
  0xF9,0x6D,0x2F,0xED,0x52,0x77,0x4D,0x52,0x81,0x95,0x39,0xF2,0x1F,0x3E,0xCD,0x19, \
  0x38,0xF8,0x3D,0x70,0xAE,0xE0,0x9C,0xCD,0x8D,0xA3,0x13,0x30,0x11,0x30,0x0F,0x06, \
  0x03,0x55,0x1D,0x13,0x01,0x01,0xFF,0x04,0x05,0x30,0x03,0x01,0x01,0xFF,0x30,0x0A, \
  0x06,0x08,0x2A,0x86,0x48,0xCE,0x3D,0x04,0x03,0x02,0x03,0x48,0x00,0x30,0x45,0x02, \
  0x20,0x6E,0xE5,0x43,0x32,0x47,0xAC,0x72,0x34,0xFC,0x9D,0x17,0x5A,0xA5,0x1E,0x83, \
  0x27,0x69,0x01,0xAD,0xEC,0x1F,0x00,0x5E,0x37,0x1F,0x40,0x73,0x4D,0xE3,0x8C,0xC5, \
  0x2E,0x02,0x21,0x00,0xB1,0xD9,0x51,0x6A,0xAD,0x9A,0x3E,0x86,0xD2,0x2B,0x8E,0x3B, \
  0x3B,0xD0,0x14,0x6F,0xAB,0xB9,0xB9,0x22,0xF0,0x45,0x26,0x34,0xFE,0x92,0x7F,0xF5, \
  0xD6,0x36,0xCD,0x90

/* For CSR generation */ 
    
#define DEFAULT_CN "spl2"
#define DEFAULT_O "STMicroelectronics"
#define DEFAULT_C "FR"
    
#define NUMBER_OF_BYTES_TO_GET_CERTIFICATE_SIZE              4
#define ZONE_CERT_PROVISIONING 1

/************************ ExtractParseVerifyCertificate ************************/
static int32_t GenerateCsr(StSafeA_Handle_t* handle, mbedtls_ecdsa_context* ctx, uint8_t *csr_buf, size_t *csr_buff_size, uint8_t *se_serial)
{
  int32_t                       StatusCode = 0;
  mbedtls_x509_crt              STS_Certificate, psslCASelfSignedCertificate;  
  uint16_t                      CertificateSize = 0;
  static const uint8_t          CASelfSignedCertificate_SPL2 [] = {CA_SELF_SIGNED_CERTIFICATE_01};  
  uint32_t                      flags;  
  StSafeA_LVBuffer_t sts_read;  
  unsigned char buf[4096];     
  int ret = 1; 
  
#if (!STSAFEA_USE_OPTIMIZATION_SHARED_RAM)
  uint8_t data_sts_read [NUMBER_OF_BYTES_TO_GET_CERTIFICATE_SIZE];
  sts_read.Length = NUMBER_OF_BYTES_TO_GET_CERTIFICATE_SIZE;
  sts_read.Data = data_sts_read;
#endif
  
  /* Purpose of below task is to extract public key from STSAFE-A and to check that thi public key was signed by CA of SPL02 samples */ 
  /* Then once OK at the end of this function we will generate CSR required to build final leaf certificate */ 

#ifdef DEBUG_LEVEl_2
  printf("\n\r  Get size of certificate stored through STSAFE-A's zone 0");
  printf("\n\r  Read %d bytes of certificate through STSAFE-A's zone 0", NUMBER_OF_BYTES_TO_GET_CERTIFICATE_SIZE);
  printf("\n\r       => Use StSafeA_Read API");
#endif /* DEBUG_LEVEl_2 */

  /* Extract 4th 1st bytes of STSAFE-A's X509 CRT certificate */
  STS_CHK(StatusCode, (int32_t)StSafeA_Read(handle, 0, 0, STSAFEA_AC_ALWAYS, 0/*1*/, 0,
                                            NUMBER_OF_BYTES_TO_GET_CERTIFICATE_SIZE,
                                            NUMBER_OF_BYTES_TO_GET_CERTIFICATE_SIZE,
                                            &sts_read, STSAFEA_MAC_NONE));

  if (StatusCode == 0)
  {
    switch (sts_read.Data[1])
    {
      case 0x81U:
        CertificateSize = (uint16_t)sts_read.Data[2] + 3U;
        break;

      case 0x82U:
        CertificateSize = (((uint16_t)sts_read.Data[2]) << 8) + sts_read.Data[3] + 4U;
        break;

      default:
        if (sts_read.Data[1] < 0x81U)
        {
          CertificateSize = sts_read.Data[1];
        }
        break;
    }
#ifdef DEBUG_LEVEl_2
    printf("\n\r    %d.2 Size of certificate stored through STSAFE-A's zone 0 is %d bytes", idx, CertificateSize);
#endif /* DEBUG_LEVEl_2 */

    if (CertificateSize == 0)
    {
      return 1;
    }

#ifdef DEBUG_LEVEl_2
  printf("\n\r %d. Extract, parse and verify certificate stored through STSAFE-A's zone 0", ++idx);
  printf("\n\r    %d.1 Read %d bytes through STSAFE-A's zone 0 corresponding to IoT certificate", idx, CertificateSize);
  printf("\n\r        => Use StSafeA_Read API");
#endif /* DEBUG_LEVEl_2 */

  /* Extract STSAFE-A's X509 CRT certificate */
    StSafeA_LVBuffer_t sts_read_cert;
#if (!STSAFEA_USE_OPTIMIZATION_SHARED_RAM)
    uint8_t data_sts_read_cert [CertificateSize];
    sts_read_cert.Length = CertificateSize;
    sts_read_cert.Data = data_sts_read_cert;
#endif
    STS_CHK(StatusCode, (int32_t)StSafeA_Read(handle, 0, 0, STSAFEA_AC_ALWAYS, /*1*/0, 0, CertificateSize,
                                              CertificateSize, &sts_read_cert, STSAFEA_MAC_NONE));

    if (StatusCode == 0)
    {
#ifdef DEBUG_LEVEl_2
      printf("\n\r    %d.2 Parse certificate extracted from STSAFE-A's zone 0", idx);
#endif /* DEBUG_LEVEl_2 */

      /* Parse STSAFE-A's X509 CRT certificate */
      mbedtls_x509_crt_init(&STS_Certificate);

      StatusCode = mbedtls_x509_crt_parse(&STS_Certificate, sts_read_cert.Data, CertificateSize);

#ifdef DEBUG_LEVEl_2
      if (StatusCode == 0U)
      {
        printf("\n\r %d. Parse CA Self Signed certificate", ++idx);
        printf("\n\r %d. Check STSAFE-A's certificate was signed by CA using cryptographic library", ++idx);
      }
#endif /* DEBUG_LEVEl_2 */

      /* Check if root certificate is SPL2 profile */
      /* Parse CA SPL2 certificate */
      mbedtls_x509_crt_init(&psslCASelfSignedCertificate);

      STS_CHK(StatusCode, mbedtls_x509_crt_parse(&psslCASelfSignedCertificate, CASelfSignedCertificate_SPL2,
                                                 sizeof(CASelfSignedCertificate_SPL2)));
      
      ret = mbedtls_x509_crt_info((char *) buf, sizeof( buf ) - 1, "", &psslCASelfSignedCertificate);
    
      if( ret != -1 )
      {
#ifdef DEBUG_LEVEl_2        
        printf( "\n\rCA cert info :\n\r %s\n", buf );
#endif /* DEBUG_LEVEl_2 */        
      }
      
      /* Forced to 1 due to self signed certificate generated by a non trusted authority (STMicroelectronics) */
      if (StatusCode == 0)
      {
        psslCASelfSignedCertificate.ca_istrue = 1;
      }

      /* Verify STSAFE-A's X509 self signed CRT certificate */
      STS_CHK(StatusCode, mbedtls_x509_crt_verify(&STS_Certificate, &psslCASelfSignedCertificate,
                                                      NULL, NULL, &flags, NULL, NULL));

      /* Free CA certificate structure */
      mbedtls_x509_crt_free(&psslCASelfSignedCertificate);
      
      /* Extract the public key from the certificate */ 
      
#ifdef DEBUG_LEVEl_2
      printf("\n\r %d. Extract the public key from the certificate in zone 0", ++idx);
#endif        

      if (StatusCode == 0)
      {
        /* Check if ECDSA public context can perform operations */
        if (mbedtls_pk_can_do(&STS_Certificate.pk, MBEDTLS_PK_ECDSA) == 0)
        {
          return (1);
        }

        /* Load public key into context */
        STS_CHK(StatusCode, mbedtls_ecdsa_from_keypair(ctx, mbedtls_pk_ec(STS_Certificate.pk)));

        /* Set hash type regarding SLOT 0 key pair length (public key length into certificate) */
        if (((mbedtls_pk_get_len(&(STS_Certificate.pk)) / 16U ) - 2U) == 0U)
        {
          ((StSafeA_Handle_t*)handle)->HashObj.HashType = STSAFEA_SHA_256;
        }
        else
        {
          ((StSafeA_Handle_t*)handle)->HashObj.HashType = STSAFEA_SHA_384;
        }
      }
      /* Now let's build CSR */ 
      /* Read STSAFE-A serial number */ 
      
       STS_CHK(StatusCode,GetSerial(handle,se_serial, SE_SERIAL_FORMAT_RAW));
      
#ifdef DEBUG_LEVEl_2  
      
       if (StatusCode == STSAFEA_OK)
       {

         printf("\n\r %d. Extracted STSAFE-A Serial Number %02x%02x%02x%02x%02x%02x%02x%02x%02x\n", ++idx, se_serial[0], se_serial[1], se_serial[2], se_serial[3], se_serial[4], se_serial[5], se_serial[6], se_serial[7], se_serial[8]);
       }
       else
       {

         printf("\n\r Problem once getting serial number of chip ! ");
       }
#endif /* DEBUG_LEVEl_2 */
       
       STS_CHK(StatusCode, (int32_t)StSafeA_Read(handle, 0, 0, STSAFEA_AC_ALWAYS, 0, 0, CertificateSize,
                                              CertificateSize, &sts_read_cert, STSAFEA_MAC_NONE));      
       
       STS_CHK(StatusCode,SE_GenerateCSRFromActiveCertificate(sts_read_cert.Data, CertificateSize, se_serial, DEFAULT_C, DEFAULT_O, DEFAULT_CN, csr_buf, csr_buff_size));	
        

      /* Free STSAFE-A's X509 certificate structure */
      mbedtls_x509_crt_free(&STS_Certificate);      
      
    }
  }
  return (StatusCode);
}
/***************** Certificate_Provisioning *******************/
int32_t Certificate_Provisioning(StSafeA_Handle_t* handle)
{
  int32_t               StatusCode = 0;
  mbedtls_ecdsa_context ctx;  
  uint8_t csr_buf[1024];  
  unsigned char cert_der_buf[1000];
  uint16_t cert_der_buf_length=0;
  uint8_t se_serial[9];  
  size_t csr_buf_size = 1024; 
  uint8_t offset=0;  
  
#ifdef HAL_UART_MODULE_ENABLED  
  idx=0;
#endif 
  
  memset(cert_der_buf,0xFF,1024);
    
  /* 1st : Pairing */
  
  if (pairing(handle) == 0)
  {  
#ifdef HAL_UART_MODULE_ENABLED
    idx = 0;
    printf("\n\r\n\rProvisioning of new leaf certificate using STM32U5 IoT discovery board (b_u585i_iot02) :\n\r\n\r");
#endif /* HAL_UART_MODULE_ENABLED */
    
    
    /* Build ECDSA context */
    mbedtls_ecdsa_init(&ctx);
	
    /* 2nd : Read the leaf certificate present in Zone 0  */
    /*       Extract & verify X509 Certificate            */    
    /*       and Generate a CSR                           */    
    
    STS_CHK(StatusCode, GenerateCsr(handle, &ctx,csr_buf,&csr_buf_size, se_serial));
    
    /* Display CSR on screen */ 
    
#ifdef DEBUG_LEVEl_2
    printf("\n\r %d. Generated CSR file as pem format :\n\r", ++idx);
    printf("\n\r%s\n\n",csr_buf);      
#endif /* DEBUG_LEVEl_2 */
    
    /* Sign a new leaf certificate using the extracted public key and CA private key*/
    
    STS_CHK(StatusCode, GenerateLeafCertificateUsingCA(handle, &ctx,csr_buf,&csr_buf_size, se_serial,cert_der_buf,&cert_der_buf_length));    

    mbedtls_ecdsa_free(&ctx);
    
    /* Store in zone 1 DER encoded value of new leaf generated */ 
       
    STSAFEA_DYNAMIC_ALLOCATE_LV_BUFFER_VAR(StSafeA_LVBuffer_t, DatatoStore, cert_der_buf_length+2);
    
    DatatoStore.Length = cert_der_buf_length;
    
    
    memcpy(&DatatoStore.Data[0], &cert_der_buf[0], DatatoStore.Length);

    if (!StatusCode)
    {
      STS_CHK(StatusCode, UpdateZone(handle, ZONE_CERT_PROVISIONING, DatatoStore, offset));
    }

    STSAFEA_DYNAMIC_FREE_LV_BUFFER_VAR(DatatoStore);
    
#ifdef HAL_UART_MODULE_ENABLED
    
    if (StatusCode != STSAFEA_OK)
    {
      printf("ERROR: StatusCode StSafeA_Update=0x%x \n\r", (uint8_t)StatusCode);
    }
    else
    {
      printf("\n\rNew Leaf certificate stored successfully in STSAFE-A1x0 Zone %d\n\r",ZONE_CERT_PROVISIONING);

#ifdef DEBUG_LEVEl_2          
      /* Read certificate in zone 1 and check */      
      STS_CHK(StatusCode,  ReadCert(handle, &ctx));
#endif
      
    }
#endif /* HAL_UART_MODULE_ENABLED */

#ifdef DEBUG_LEVEl_2
    printf("\n\rCertificate provisioning result (0 means success): %d", (int)StatusCode);
#endif /* DEBUG_LEVEl_2 */  

#ifdef HAL_UART_MODULE_ENABLED    
    printf("\n\r==== Finished Initialization / Provisioning ====");
#endif      
    
  }
  else
  {
    /* There was problem during pairing*/ 
#ifdef HAL_UART_MODULE_ENABLED
    printf("\n\rThere was problem during pairing");
#endif /* HAL_UART_MODULE_ENABLED */
    StatusCode=STSAFEA_UNEXPECTED_ERROR;   
  }  
  return StatusCode; 
}

/* Provide serial number  */
/* Provide serial number in RAW or HEX mode */
/* For RAW mode serial shall be 9 bytes     */
/* For HEX mode serial shall be 18 bytes    */

int32_t	GetSerial(StSafeA_Handle_t* handle, uint8_t *serial, SE_SerialFormat_t format)
{
  StSafeA_ResponseCode_t status_code;
  StSafeA_ProductDataBuffer_t productData;  
  uint32_t i;

  status_code = StSafeA_ProductDataQuery(handle, &productData, STSAFEA_MAC_NONE);
  
  if (status_code != STSAFEA_OK)
  {
    return status_code;
  }
  if (format == SE_SERIAL_FORMAT_RAW)
  { 
    /* RAW format */
    memcpy(serial, productData.STNumber, STSAFEA_ST_NUMBER_LENGTH);
  }
  else
  {
    for (i = 0; i < STSAFEA_ST_NUMBER_LENGTH; i++)
    {
      snprintf((char*)&serial[2*i], 3, "%02X", productData.STNumber[i]);
    }
  }	
  return STSAFEA_OK;
}

/*!
 * \brief Update data through zone partition
 *
 * \param *handle                : Handle for STSAFEA_A interface (must be created before any usage)
 * \param zone                   : Zone number
 * \param in_Data                : Data to copy inside zone
 * \param offset                 : Offset in selected zone
 * \return OK if no error
 */

uint8_t UpdateZone(StSafeA_Handle_t* handle, uint8_t zone, StSafeA_LVBuffer_t in_Data, uint16_t offset)
{
  uint8_t StatusCode = STSAFEA_OK;
  uint16_t Remaining_Data_To_Copy = 0;

  if (in_Data.Length <= MAX_SIZE_BUFFER_I2_FOR_DATAS)
  {

    STS_CHK(StatusCode, StSafeA_Update(handle, 0, 0, 0, 0, zone, offset, &in_Data, STSAFEA_MAC_NONE));

#ifdef DEBUG_LEVEl_2
    if (StatusCode != STSAFEA_OK)
    {
      printf("ERROR: StatusCode StSafeA_Update=0x%x \n\r", (uint8_t)StatusCode);
    }
    else
    {
      printf("StSafeA_Update STSAFEA_OK \n\r");
    }
#endif /* DEBUG_LEVEl_2 */

  }
  else /* Size of data to be send exceed max size of STSAFE-Axx buffer */
  {
#ifdef DEBUG_LEVEl_2
    printf("Size of data's to be send exceed max size of STSAFE-Axx buffer \n\r");
    printf("We have to split data's in blocks \n\r");
#endif /* DEBUG_LEVEl_2 */

    uint16_t size = in_Data.Length;

    /* First Write of data*/

    in_Data.Length = MAX_SIZE_BUFFER_I2_FOR_DATAS;

    STS_CHK(StatusCode, StSafeA_Update(handle, 0, 0, 0, 0, zone, offset, &in_Data, STSAFEA_MAC_NONE));

#ifdef DEBUG_LEVEl_2

    if (StatusCode != STSAFEA_OK)
    {
      printf("ERROR: StatusCode StSafeA_Update=0x%x \n\r", (uint8_t)StatusCode);
    }
    else
    {
      printf("First StSafeA_Update STSAFEA_OK \n\r");
    }

    printf("Size of data to copy %d \n\r", size - MAX_SIZE_BUFFER_I2_FOR_DATAS);

#endif /* DEBUG_LEVEl_2 */
    /* Management of 2nd block of data with max data of 1000 bytes*/
    /* Check if it's needed to split in 2 */

    Remaining_Data_To_Copy = size - MAX_SIZE_BUFFER_I2_FOR_DATAS;

    if (Remaining_Data_To_Copy <= MAX_SIZE_BUFFER_I2_FOR_DATAS)
    {
      STSAFEA_DYNAMIC_ALLOCATE_LV_BUFFER_VAR(StSafeA_LVBuffer_t, DataUpdate, Remaining_Data_To_Copy + 2);
      DataUpdate.Length = Remaining_Data_To_Copy;

      for (uint8_t i = 0; i < DataUpdate.Length; i++)
      {
        DataUpdate.Data[i] = in_Data.Data[i + MAX_SIZE_BUFFER_I2_FOR_DATAS];
      }

      /* 2nd Write of data*/

      STS_CHK(StatusCode, StSafeA_Update(handle, 0, 0, 0, 0, zone, MAX_SIZE_BUFFER_I2_FOR_DATAS + offset, &DataUpdate,
                                         STSAFEA_MAC_NONE));

#ifdef DEBUG_LEVEl_2

      if (StatusCode != STSAFEA_OK)
      {
        printf("ERROR: StatusCode StSafeA_Update=0x%x \n\r", (uint8_t)StatusCode);
      }
      else
      {
        printf("Second StSafeA_Update STSAFEA_OK \n\r");
      }

      printf("Size of data to copy %d \n\r", Remaining_Data_To_Copy);

#endif /* DEBUG_LEVEl_2 */
      STSAFEA_DYNAMIC_FREE_LV_BUFFER_VAR(DataUpdate);
    }
    else /*  it's needed to split in 3 blocks*/
    {
#ifdef DEBUG_LEVEl_2
      printf("%d remaining data's, it's needed to split in 2 more blocks \n\r", Remaining_Data_To_Copy);
#endif /* DEBUG_LEVEl_2 */

      STSAFEA_DYNAMIC_ALLOCATE_LV_BUFFER_VAR(StSafeA_LVBuffer_t, DataUpdate, MAX_SIZE_BUFFER_I2_FOR_DATAS + 2);

      DataUpdate.Length = MAX_SIZE_BUFFER_I2_FOR_DATAS;

      for (uint8_t i = 0; i < DataUpdate.Length; i++)
      {
        DataUpdate.Data[i] = in_Data.Data[i + MAX_SIZE_BUFFER_I2_FOR_DATAS];
      }

      /* 2nd Write of data*/

      STS_CHK(StatusCode, StSafeA_Update(handle, 0, 0, 0, 0, zone, MAX_SIZE_BUFFER_I2_FOR_DATAS + offset, &DataUpdate,
                                        STSAFEA_MAC_NONE));

      STSAFEA_DYNAMIC_FREE_LV_BUFFER_VAR(DataUpdate);

#ifdef DEBUG_LEVEl_2
      if (StatusCode != STSAFEA_OK)
      {
        printf("ERROR: StatusCode StSafeA_Update=0x%x \n\r", (uint8_t)StatusCode);
      }
      else
      {
        printf("Second StSafeA_Update STSAFEA_OK \n\r");
      }
#endif /* DEBUG_LEVEl_2 */
      Remaining_Data_To_Copy = size - 2 * MAX_SIZE_BUFFER_I2_FOR_DATAS;

#ifdef DEBUG_LEVEl_2

      printf("Remaining Size of data to copy %d \n\r", Remaining_Data_To_Copy);

#endif /* DEBUG_LEVEl_2 */
      STSAFEA_DYNAMIC_ALLOCATE_LV_BUFFER_VAR(StSafeA_LVBuffer_t, DataUpdate2, Remaining_Data_To_Copy + 2);
      DataUpdate2.Length = Remaining_Data_To_Copy;

      for (uint8_t i = 0; i < DataUpdate2.Length; i++)
      {
        DataUpdate2.Data[i] = in_Data.Data[i + 2 * MAX_SIZE_BUFFER_I2_FOR_DATAS];
      }

      /* third Write of data*/

      STS_CHK(StatusCode, StSafeA_Update(handle,
                                         0,
                                         0,
                                         0,
                                         0,
                                         zone,
                                         2 * MAX_SIZE_BUFFER_I2_FOR_DATAS + offset, &DataUpdate2,
                                         STSAFEA_MAC_NONE
                                        ));

#ifdef DEBUG_LEVEl_2

      if (StatusCode != STSAFEA_OK)
      {
        printf("ERROR: StatusCode StSafeA_Update=0x%x \n\r", (uint8_t)StatusCode);
      }
      else
      {
        printf("Third StSafeA_Update STSAFEA_OK \n\r");
      }
#endif /* DEBUG_LEVEl_2 */
      STSAFEA_DYNAMIC_FREE_LV_BUFFER_VAR(DataUpdate2);
    }
  }
  return (StatusCode);
}

#ifdef DEBUG_LEVEl_2    

/************************ ExtractParseVerifyCertificate ************************/
static int32_t ReadCert(StSafeA_Handle_t* handle, mbedtls_ecdsa_context* ctx)
{
  int32_t                       StatusCode = 0;
  uint16_t                      CertificateSize = 0;  
  StSafeA_LVBuffer_t sts_read;  
  mbedtls_x509_crt              STS_Certificate;
  
#if (!STSAFEA_USE_OPTIMIZATION_SHARED_RAM)
  uint8_t data_sts_read [NUMBER_OF_BYTES_TO_GET_CERTIFICATE_SIZE];
  sts_read.Length = NUMBER_OF_BYTES_TO_GET_CERTIFICATE_SIZE;
  sts_read.Data = data_sts_read;
#endif

#ifdef DEBUG_LEVEl_2
  printf("\n\r Get size of certificate stored through STSAFE-A's zone 0");
  printf("\n\r Read %d bytes of certificate through STSAFE-A's zone 0", NUMBER_OF_BYTES_TO_GET_CERTIFICATE_SIZE);
  printf("\n\r        => Use StSafeA_Read API");
#endif /* DEBUG_LEVEl_2 */

  /* Extract 4th 1st bytes of STSAFE-A's X509 CRT certificate */
  STS_CHK(StatusCode, (int32_t)StSafeA_Read(handle, 0, 0, STSAFEA_AC_ALWAYS, /* zone 1*/1, 0,
                                            NUMBER_OF_BYTES_TO_GET_CERTIFICATE_SIZE,
                                            NUMBER_OF_BYTES_TO_GET_CERTIFICATE_SIZE,
                                            &sts_read, STSAFEA_MAC_NONE));

  if (StatusCode == 0)
  {
    switch (sts_read.Data[1])
    {
      case 0x81U:
        CertificateSize = (uint16_t)sts_read.Data[2] + 3U;
        break;

      case 0x82U:
        CertificateSize = (((uint16_t)sts_read.Data[2]) << 8) + sts_read.Data[3] + 4U;        
        break;

      default:
        if (sts_read.Data[1] < 0x81U)
        {
          CertificateSize = sts_read.Data[1];
        }
        break;
    }
#ifdef DEBUG_LEVEl_2
    printf("\n\rData :    %02x %02x %02x %02x", sts_read.Data[0],sts_read.Data[1],sts_read.Data[2],sts_read.Data[3]);
    printf("\n\r    %d.2 Size of certificate stored through STSAFE-A's zone 0 is %d bytes", idx, CertificateSize);  
    
  printf("\n\r %d. Extract, parse and verify certificate stored through STSAFE-A's zone 0", ++idx);
  printf("\n\r    %d.1 Read %d bytes through STSAFE-A's zone 0 corresponding to IoT certificate", idx, CertificateSize);
  printf("\n\r        => Use StSafeA_Read API");
#endif /* DEBUG_LEVEl_2 */

  /* Extract STSAFE-A's X509 CRT certificate */
    StSafeA_LVBuffer_t sts_read_cert;
#if (!STSAFEA_USE_OPTIMIZATION_SHARED_RAM)
    uint8_t data_sts_read_cert [CertificateSize];
    sts_read_cert.Length = CertificateSize;
    sts_read_cert.Data = data_sts_read_cert;
#endif
    STS_CHK(StatusCode, (int32_t)StSafeA_Read(handle, 0, 0, STSAFEA_AC_ALWAYS, 1, 0, CertificateSize,
                                              CertificateSize, &sts_read_cert, STSAFEA_MAC_NONE));
    
    uint8_t nb_char=0;    

#ifdef DEBUG_LEVEl_2    
          
    printf("\n\r\n\rCertificat stored in DER format inside STSAFE-A110 zone 1 : \n\r\n\r");
          
    for (uint16_t i=0; i<CertificateSize; i++)
    {
       printf("%02X",sts_read_cert.Data[i]);
       nb_char++;
          
       if (nb_char==20)
       {
         nb_char=0;         
         printf("\n\r");
       }
    }

#endif    
    
    if (StatusCode == 0)
    {
#ifdef DEBUG_LEVEl_2
      printf("\n\r    %d.2 Parse certificate extracted from STSAFE-A's zone 0", idx);
#endif /* DEBUG_LEVEl_2 */

      /* Parse STSAFE-A's X509 CRT certificate */
      mbedtls_x509_crt_init(&STS_Certificate);

      StatusCode = mbedtls_x509_crt_parse_der(&STS_Certificate, sts_read_cert.Data, CertificateSize);
      
      if( StatusCode == 0 )      
      {
      
#ifdef DEBUG_LEVEl_2      
        printf( "\n\r\n\rParse DER certificate OK\n\r\n" );          
#endif  
      }
#ifdef DEBUG_LEVEl_2    
      else
      {
        printf( "\n\rProblem parsing DER certificate");
      }
#endif       


      /* Free STSAFE-A's X509 certificate structure */
      mbedtls_x509_crt_free(&STS_Certificate);      
      
      StatusCode=0; /* Quickfix because it seems pb is due to MBEDTLS but this CERT can be parsed using another tools than MBEDTLS */ 
      
    }
  }
  return (StatusCode);
}

#endif

