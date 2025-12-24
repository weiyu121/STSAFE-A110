/**
  ******************************************************************************
  * @file    secret_establishment.c
  * @author  SMD application team
  * @version V3.1.1
  * @brief   Key establishment use case using STSAFE-A and STM32 Cube cryptographic library.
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

#include "stm32l4xx_nucleo.h"
#ifdef HAL_UART_MODULE_ENABLED
#include <stdio.h>
#endif /* HAL_UART_MODULE_ENABLED */

#include "stsafea_interface_conf.h"
#ifdef MCU_PLATFORM_INCLUDE
#include MCU_PLATFORM_INCLUDE
#endif /* MCU_PLATFORM_INCLUDE */

#include "stsafea_core.h"

#include "crypto.h"
#include "x509.h"

#define STSAFE_SPL02_PROFILE

#define NIST_P_256
//#define NIST_P_384
//#define BRAINPOOL_P_256
//#define BRAINPOOL_P_384

#define CRYPTO_BUFFER_SIZE                  2176

#define STS_CHK(ret, f)                     if ((ret) == 0) { (ret) = (f); }

#if defined(STSAFE_A100)
#define STSAFEA_KEY_SLOT_EPHEMERAL          STSAFEA_KEY_SLOT_1
#endif

#ifdef HAL_UART_MODULE_ENABLED
static uint8_t idx = 0;
#endif /* HAL_UART_MODULE_ENABLED */


static const uint8_t HostPrivateKey [] =
{
#if defined (NIST_P_256)
  0xED,0x2C,0xA6,0xE4,0x06,0xEA,0xE1,0xD7,0x3E,0x4A,0x1B,0x24,0x5D,0xF0,0xF0,0x60,
  0xEC,0xC3,0xE5,0x3F,0x13,0xE8,0x09,0xC5,0x53,0x51,0x23,0xE3,0xB5,0x71,0x2F,0xD4
#elif defined(NIST_P_384)
  0x6F,0x3E,0x90,0x2F,0xB4,0x2D,0x3F,0x0C,0x97,0x4B,0xB8,0x51,0x93,0x7A,0xEB,0xD3,0xE8,0xF0,0x99,0xBB,0xA0,0xE7,0xEF,0x6E,
  0x75,0xA7,0xE4,0x04,0x7A,0xCC,0x8F,0xCA,0x23,0x81,0xAF,0x8E,0x4F,0xE6,0x79,0xA7,0xA2,0x67,0x7A,0x06,0x60,0x54,0x51,0xBF
#elif defined(BRAINPOOL_P_256)
  0x62,0x2B,0x7C,0x81,0x9B,0x72,0x84,0xC5,0xFB,0x23,0xC2,0x1C,0x75,0x1E,0x84,0x1A,
  0x24,0x07,0xDF,0x1F,0x3E,0xAD,0x26,0x40,0x86,0x88,0xBE,0x7B,0x8D,0xBD,0xB8,0xA8
#elif defined(BRAINPOOL_P_384)
  0x7C,0x04,0x8D,0x48,0x8E,0x07,0xE6,0xA2,0x77,0xCA,0x54,0x53,0xD0,0x98,0xEA,0x19,0x3D,0xE0,0xFD,0xFD,0xE9,0x42,0x82,0x1B,
  0x58,0x54,0x03,0x8C,0xAF,0x7F,0xD3,0x37,0x55,0xC5,0xDD,0x74,0x4F,0x23,0x5C,0xE1,0x37,0xE7,0x41,0xAE,0x18,0xA4,0x2E,0xDC
#endif
};

static uint8_t HostPublicXKey [] =
{
#if defined (NIST_P_256)
  0xAB,0x06,0x01,0x5B,0x1B,0xEC,0x73,0xA1,0x25,0x4A,0xA1,0x84,0x66,0x0D,0xB9,0x9F,
  0xAE,0xC9,0x60,0x3F,0xE8,0x9D,0xD0,0x74,0x54,0xE7,0xD1,0x3D,0x30,0x1D,0xCF,0x25
#elif defined(NIST_P_384)
  0x43,0xC7,0x9F,0x77,0x63,0x0E,0xE2,0xBF,0xF7,0x6E,0x8B,0xC3,0x11,0x64,0xC5,0xA4,0xE5,0xE6,0x9F,0xA8,0x67,0xDC,0x83,0xB2,
  0x97,0xEA,0xA6,0x03,0x25,0x2B,0xEA,0x84,0x5B,0xC4,0x5D,0x6D,0xC2,0xCA,0x11,0x53,0xFA,0x42,0x79,0x96,0xC3,0xF6,0x8B,0x6B
#elif defined(BRAINPOOL_P_256)
  0x6E,0x46,0xB4,0xF8,0x6A,0xF2,0xAB,0x1C,0x84,0x46,0xCE,0x0D,0x58,0x37,0x43,0xD4,
  0x97,0xCB,0x27,0xF6,0x43,0xCD,0x6F,0x0E,0x4C,0xF6,0x6E,0x6B,0x65,0x31,0x98,0x86
#elif defined(BRAINPOOL_P_384)
  0x5E,0xA1,0x2E,0xA1,0xF9,0x40,0xF5,0x1F,0x94,0x11,0x27,0x48,0xBA,0x80,0x7F,0x73,0x9A,0x3C,0xB8,0xE9,0x94,0x55,0xA1,0x79,
  0xB3,0xAE,0x6E,0x37,0xD3,0xEB,0x00,0x73,0x97,0x15,0x6D,0x9B,0x62,0x86,0xF8,0xC1,0x41,0xDC,0x3D,0x54,0x14,0xB3,0x12,0x43
#endif
};

static uint8_t HostPublicYKey [] =
{
#if defined (NIST_P_256)
  0xA6,0xF7,0x32,0x40,0xF7,0x9D,0x81,0x8A,0xB0,0x72,0x3C,0x8E,0x1C,0xE5,0xDC,0xCB,
  0x07,0x72,0x0A,0x2A,0x7A,0x71,0xC5,0x26,0x3B,0xC9,0x89,0xD9,0x1E,0xCD,0x98,0x23
#elif defined(NIST_P_384)
  0x03,0x6D,0x24,0x9D,0x61,0x9B,0xAA,0xCD,0x35,0x7D,0xA4,0xDC,0xD7,0xC0,0x75,0x69,0xC2,0x11,0x47,0x8B,0xDA,0x13,0xE8,0xFE,
  0x6A,0x7B,0xFF,0x95,0x19,0xB1,0xB9,0x3B,0xCF,0x86,0xC3,0xF0,0x2E,0x49,0xC1,0xB8,0x54,0x5E,0xC8,0xAF,0x74,0xCF,0x40,0xB6
#elif defined(BRAINPOOL_P_256)
  0x0E,0x2B,0x40,0xE2,0x75,0xF0,0x81,0x82,0x53,0xEF,0x6B,0x4C,0xF0,0x43,0x30,0x17,
  0xAD,0x04,0xA8,0xCC,0xF9,0xB7,0x23,0xAE,0x98,0x83,0xDB,0xAD,0x54,0x36,0x18,0x45
#elif defined(BRAINPOOL_P_384)
  0x40,0x96,0x93,0xD5,0x61,0x50,0xDE,0x1C,0x8C,0x4C,0xC1,0x5B,0x29,0x0C,0x6B,0x15,0xF9,0x83,0x39,0xBB,0xB8,0xE0,0x55,0x9D,
  0xB0,0x57,0xFE,0xF1,0x7A,0x2C,0x1D,0x89,0xA6,0xCA,0xEB,0xEB,0xFF,0x47,0xD9,0x85,0x24,0x7B,0x31,0xB6,0x8F,0x32,0x88,0x4F
#endif
};


int32_t SecretEstablishment(StSafeA_Handle_t* handle);
static int32_t BuildContext(StSafeA_Handle_t* handle, EC_stt *EC_st);
static int32_t GenerateEphemeralKeyPair(StSafeA_Handle_t* handle, EC_stt *EC_st, ECpoint_stt **PubKey,
                                        membuf_stt *Crypto_Buffer);
static int32_t ComputeSharedSecret(StSafeA_Handle_t* handle, EC_stt *EC_st, ECpoint_stt **PubKey,
                                   membuf_stt *Crypto_Buffer);


/********************** Build context **********************/
static int32_t BuildContext(StSafeA_Handle_t* handle, EC_stt *EC_st)
{
#if defined (NIST_P_256)
  handle->HashObj.HashType = STSAFEA_SHA_256;

  extern const uint8_t P_256_a[32];
  extern const uint8_t P_256_b[32];
  extern const uint8_t P_256_p[32];
  extern const uint8_t P_256_n[32];
  extern const uint8_t P_256_Gx[32];
  extern const uint8_t P_256_Gy[32];

  EC_st->pmA = P_256_a;
  EC_st->pmB = P_256_b;
  EC_st->pmP = P_256_p;
  EC_st->pmN = P_256_n;
  EC_st->pmGx = P_256_Gx;
  EC_st->pmGy = P_256_Gy;
  EC_st->mAsize = (int32_t)sizeof(P_256_a);
  EC_st->mBsize = (int32_t)sizeof(P_256_b);
  EC_st->mPsize = (int32_t)sizeof(P_256_p);
  EC_st->mNsize = (int32_t)sizeof(P_256_n);
  EC_st->mGxsize = (int32_t)sizeof(P_256_Gx);
  EC_st->mGysize = (int32_t)sizeof(P_256_Gy);
  return(0);

#elif defined(NIST_P_384)
  handle->HashObj.HashType = STSAFEA_SHA_384;

  extern const uint8_t P_384_a[48];
  extern const uint8_t P_384_b[48];
  extern const uint8_t P_384_p[48];
  extern const uint8_t P_384_n[48];
  extern const uint8_t P_384_Gx[48];
  extern const uint8_t P_384_Gy[48];

  EC_st->pmA = P_384_a;
  EC_st->pmB = P_384_b;
  EC_st->pmP = P_384_p;
  EC_st->pmN = P_384_n;
  EC_st->pmGx = P_384_Gx;
  EC_st->pmGy = P_384_Gy;
  EC_st->mAsize = (int32_t)sizeof(P_384_a);
  EC_st->mBsize = (int32_t)sizeof(P_384_b);
  EC_st->mPsize = (int32_t)sizeof(P_384_p);
  EC_st->mNsize = (int32_t)sizeof(P_384_n);
  EC_st->mGxsize = (int32_t)sizeof(P_384_Gx);
  EC_st->mGysize = (int32_t)sizeof(P_384_Gy);
  return(0);

#elif defined(BRAINPOOL_P_256)
  handle->HashObj.HashType = STSAFEA_SHA_256;

  extern const uint8_t brainpoolP256r1_a[32];
  extern const uint8_t brainpoolP256r1_b[32];
  extern const uint8_t brainpoolP256r1_p[32];
  extern const uint8_t brainpoolP256r1_n[32];
  extern const uint8_t brainpoolP256r1_Gx[32];
  extern const uint8_t brainpoolP256r1_Gy[32];

  EC_st->pmA = brainpoolP256r1_a;
  EC_st->pmB = brainpoolP256r1_b;
  EC_st->pmP = brainpoolP256r1_p;
  EC_st->pmN = brainpoolP256r1_n;
  EC_st->pmGx = brainpoolP256r1_Gx;
  EC_st->pmGy = brainpoolP256r1_Gy;
  EC_st->mAsize = (int32_t)sizeof(brainpoolP256r1_a);
  EC_st->mBsize = (int32_t)sizeof(brainpoolP256r1_b);
  EC_st->mPsize = (int32_t)sizeof(brainpoolP256r1_p);
  EC_st->mNsize = (int32_t)sizeof(brainpoolP256r1_n);
  EC_st->mGxsize = (int32_t)sizeof(brainpoolP256r1_Gx);
  EC_st->mGysize = (int32_t)sizeof(brainpoolP256r1_Gy);
  return(0);

#elif defined(BRAINPOOL_P_384)
  handle->HashObj.HashType = STSAFEA_SHA_384;

  extern const uint8_t brainpoolP384r1_a[48];
  extern const uint8_t brainpoolP384r1_b[48];
  extern const uint8_t brainpoolP384r1_p[48];
  extern const uint8_t brainpoolP384r1_n[48];
  extern const uint8_t brainpoolP384r1_Gx[48];
  extern const uint8_t brainpoolP384r1_Gy[48];

  EC_st->pmA = brainpoolP384r1_a;
  EC_st->pmB = brainpoolP384r1_b;
  EC_st->pmP = brainpoolP384r1_p;
  EC_st->pmN = brainpoolP384r1_n;
  EC_st->pmGx = brainpoolP384r1_Gx;
  EC_st->pmGy = brainpoolP384r1_Gy;
  EC_st->mAsize = (int32_t)sizeof(brainpoolP384r1_a);
  EC_st->mBsize = (int32_t)sizeof(brainpoolP384r1_b);
  EC_st->mPsize = (int32_t)sizeof(brainpoolP384r1_p);
  EC_st->mNsize = (int32_t)sizeof(brainpoolP384r1_n);
  EC_st->mGxsize = (int32_t)sizeof(brainpoolP384r1_Gx);
  EC_st->mGysize = (int32_t)sizeof(brainpoolP384r1_Gy);
  return(0);

#elif
  /* If the curve is not valid in the stsafe context or if the field size doesn't match the curve then we return invalid */
  return(1);
#endif
}


/************************ Generate ephemeral key pair *************************/
static int32_t GenerateEphemeralKeyPair(StSafeA_Handle_t* handle, EC_stt *EC_st,
                                        ECpoint_stt **PubKey, membuf_stt *Crypto_Buffer)
{
  int32_t                       StatusCode = 0;
  uint8_t                       PointReprensentationId = 0;

  /* Declare, define and allocate memory for PubCX, PubCY */
  StSafeA_LVBuffer_t PubCX, PubCY;
#if !(STSAFEA_USE_OPTIMIZATION_SHARED_RAM)
#if defined (NIST_P_256) || defined (BRAINPOOL_P_256)
  uint8_t data_PubCX [STSAFEA_XYRS_ECDSA_SHA256_LENGTH] = {0};
  PubCX.Length = STSAFEA_XYRS_ECDSA_SHA256_LENGTH;
  uint8_t data_PubCY [STSAFEA_XYRS_ECDSA_SHA256_LENGTH] = {0};
  PubCY.Length = STSAFEA_XYRS_ECDSA_SHA256_LENGTH;
#elif defined (NIST_P_384) || defined (BRAINPOOL_P_384)
  uint8_t data_PubCX [STSAFEA_XYRS_ECDSA_SHA384_LENGTH] = {0};
  PubCX.Length = STSAFEA_XYRS_ECDSA_SHA384_LENGTH;
  uint8_t data_PubCY [STSAFEA_XYRS_ECDSA_SHA384_LENGTH] = {0};
  PubCY.Length = STSAFEA_XYRS_ECDSA_SHA384_LENGTH;
#endif
  PubCX.Data = data_PubCX;
  PubCY.Data = data_PubCY;
#endif

#ifdef HAL_UART_MODULE_ENABLED
  printf("\n\r %d. Generate ephemeral key pair using STSAFE-A usable 1 time", ++idx);
  printf("\n\r        => Use StSafeA_GenerateKeyPair API");
#endif /* HAL_UART_MODULE_ENABLED */

  /* Generate ephemeral key pair through STSAFE-A */
  STS_CHK(StatusCode, (int32_t)StSafeA_GenerateKeyPair(handle, STSAFEA_KEY_SLOT_EPHEMERAL, 0x0001U, 1U,
                                                       (STSAFEA_PRVKEY_MODOPER_AUTHFLAG_CMD_RESP_SIGNEN |
                                                        STSAFEA_PRVKEY_MODOPER_AUTHFLAG_MSG_DGST_SIGNEN |
                                                        STSAFEA_PRVKEY_MODOPER_AUTHFLAG_KEY_ESTABLISHEN),
#if defined (NIST_P_256)
                                                       STSAFEA_NIST_P_256,
                                                       STSAFEA_GET_XYRS_LEN_FROM_CURVE(STSAFEA_NIST_P_256),
                                                       &PointReprensentationId,
#elif defined(NIST_P_384)
                                                       STSAFEA_NIST_P_384,
                                                       STSAFEA_GET_XYRS_LEN_FROM_CURVE(STSAFEA_NIST_P_384), 
                                                       &PointReprensentationId,
#elif defined(BRAINPOOL_P_256)
                                                       STSAFEA_BRAINPOOL_P_256,
                                                       STSAFEA_GET_XYRS_LEN_FROM_CURVE(STSAFEA_BRAINPOOL_P_256), 
                                                       &PointReprensentationId,
#elif defined(BRAINPOOL_P_384)
                                                       STSAFEA_BRAINPOOL_P_384,
                                                       STSAFEA_GET_XYRS_LEN_FROM_CURVE(STSAFEA_BRAINPOOL_P_384), 
                                                       &PointReprensentationId,
#endif
#if defined (STSAFE_SPL02_PROFILE)
                                                       &PubCX, &PubCY,STSAFEA_MAC_NONE));
#else
                                                       &PubCX, &PubCY,STSAFEA_MAC_HOST_CMAC));
#endif

  if ((StatusCode == 0) &&      
      (PointReprensentationId == (uint8_t)(STSAFEA_POINT_REPRESENTATION_ID)) &&
      (PubCX.Data != NULL) && (PubCY.Data != NULL))
  {
    /* Import the public key */
#ifdef HAL_UART_MODULE_ENABLED
    printf("\n\r %d. Import the STSAFE-A's ephemeral public key through cryptographic library (private key remains into STSAFE-A)", ++idx);
#endif /* HAL_UART_MODULE_ENABLED */
    STS_CHK(StatusCode, ECCsetPointCoordinate(*PubKey, E_ECC_POINT_COORDINATE_X, PubCX.Data, (int32_t)PubCX.Length));
    STS_CHK(StatusCode, ECCsetPointCoordinate(*PubKey, E_ECC_POINT_COORDINATE_Y, PubCY.Data, (int32_t)PubCY.Length));

    /* Validate the Public Key. */
    STS_CHK(StatusCode, ECCvalidatePubKey(*PubKey, EC_st, Crypto_Buffer));
  }

  return StatusCode;
}


/************************ Asymmetric Signature Session ************************/
static int32_t ComputeSharedSecret(StSafeA_Handle_t* handle, EC_stt *EC_st, ECpoint_stt **PubKey,
                                   membuf_stt *Crypto_Buffer)
{
  int32_t                     StatusCode = 0;

#ifdef HAL_UART_MODULE_ENABLED
  printf("\n\r %d. Compute shared secret at host side using cryptographic library with STSAFE-A's ephemeral public key and host private key", ++idx);
#endif /* HAL_UART_MODULE_ENABLED */

  /* Import the host private key */
  ECCprivKey_stt              *HostPrivKey = NULL;
  STS_CHK(StatusCode, ECCinitPrivKey(&HostPrivKey, EC_st, Crypto_Buffer));
  STS_CHK(StatusCode, ECCsetPrivKeyValue(HostPrivKey, HostPrivateKey, (int32_t)(sizeof(HostPrivateKey)/sizeof(HostPrivateKey[0]))));

  /* Compute scalar at host side */
  ECpoint_stt                 *HostZ = NULL;
  STS_CHK(StatusCode, ECCinitPoint(&HostZ, EC_st, Crypto_Buffer));
  STS_CHK(StatusCode, ECCscalarMul(*PubKey, HostPrivKey, HostZ, EC_st, Crypto_Buffer));

  /* Store scalar computed at host side */
#if defined (NIST_P_256) || defined (BRAINPOOL_P_256)
  uint8_t                     HostZx[STSAFEA_XYRS_ECDSA_SHA256_LENGTH];
#elif defined (NIST_P_384) || defined (BRAINPOOL_P_384)
  uint8_t                     HostZx[STSAFEA_XYRS_ECDSA_SHA384_LENGTH];
#endif
  int32_t                     HostZxSize = 0;
  STS_CHK(StatusCode, ECCgetPointCoordinate(HostZ, E_ECC_POINT_COORDINATE_X, HostZx, &HostZxSize));

#if defined (NIST_P_256) || defined (BRAINPOOL_P_256)
  if (HostZxSize != (int32_t)STSAFEA_XYRS_ECDSA_SHA256_LENGTH)
#elif defined (NIST_P_384) || defined (BRAINPOOL_P_384)
  if (HostZxSize != (int32_t)STSAFEA_XYRS_ECDSA_SHA384_LENGTH)
#endif
  {
    return 1;
  }

  /* Free memory */
  STS_CHK(StatusCode, ECCfreePoint(&HostZ, Crypto_Buffer));
  STS_CHK(StatusCode, ECCfreePrivKey(&HostPrivKey, Crypto_Buffer));

  /* Format Host public key */
  StSafeA_LVBuffer_t HostCX;
  HostCX.Length = (uint16_t)sizeof(HostPublicXKey);
  HostCX.Data = (uint8_t *)HostPublicXKey;

  StSafeA_LVBuffer_t HostCY;
  HostCY.Length = (uint16_t)sizeof(HostPublicYKey);
  HostCY.Data = (uint8_t *)HostPublicYKey;

  /* Establish key */
  StSafeA_SharedSecretBuffer_t SharedSecret = {0};
#if !(STSAFEA_USE_OPTIMIZATION_SHARED_RAM)
#if defined (NIST_P_256) || defined (BRAINPOOL_P_256)
  uint8_t SharedKey_Data[STSAFEA_XYRS_ECDSA_SHA256_LENGTH] = {0};
#elif defined (NIST_P_384) || defined (BRAINPOOL_P_384)
  uint8_t SharedKey_Data[STSAFEA_XYRS_ECDSA_SHA384_LENGTH] = {0};
#endif
  SharedSecret.SharedKey.Data   = SharedKey_Data;
#endif

#ifdef HAL_UART_MODULE_ENABLED
  printf("\n\r %d. Compute shared secret at STSAFE-A side using STSAFE-A's ephemeral private key and host public key", ++idx);
  printf("\n\r        => Use StSafeA_EstablishKey API");
#endif /* HAL_UART_MODULE_ENABLED */

#if defined (NIST_P_256) || defined (BRAINPOOL_P_256)
  STS_CHK(StatusCode, (int32_t)StSafeA_EstablishKey(handle, STSAFEA_KEY_SLOT_EPHEMERAL, &HostCX, &HostCY, STSAFEA_XYRS_ECDSA_SHA256_LENGTH,
#if defined (STSAFE_SPL02_PROFILE)
                                                    &SharedSecret, STSAFEA_MAC_HOST_CMAC, STSAFEA_ENCRYPTION_NONE));
#else
                                                    &SharedSecret, STSAFEA_MAC_HOST_CMAC, STSAFEA_ENCRYPTION_RESPONSE));
#endif
#elif defined (NIST_P_384) || defined (BRAINPOOL_P_384)
  STS_CHK(StatusCode, (int32_t)StSafeA_EstablishKey(handle, STSAFEA_KEY_SLOT_EPHEMERAL, &HostCX, &HostCY, STSAFEA_XYRS_ECDSA_SHA384_LENGTH,
#if defined (STSAFE_SPL02_PROFILE)
                                                    &SharedSecret, STSAFEA_MAC_HOST_CMAC, STSAFEA_ENCRYPTION_NONE));
#else
                                                    &SharedSecret, STSAFEA_MAC_HOST_CMAC, STSAFEA_ENCRYPTION_RESPONSE));
#endif
#endif

  /* Compare both scalar */
  if ((StatusCode == 0) && (memcmp(HostZx, SharedSecret.SharedKey.Data, (uint32_t)HostZxSize) != 0))
  {
    StatusCode = 1;
  }

#ifdef HAL_UART_MODULE_ENABLED
  printf("\n\r %d. Verify if shared secret is identical (0 means success): %d", ++idx, (int)StatusCode);
#endif /* HAL_UART_MODULE_ENABLED */

  return StatusCode;
}


/*************************** Key Establishment *****************************/
int32_t SecretEstablishment(StSafeA_Handle_t* handle)
{
  int32_t             StatusCode = 0;

#ifdef HAL_UART_MODULE_ENABLED
  idx = 0;
  printf("\n\r\n\rKeys establishment demonstration:");
#endif /* HAL_UART_MODULE_ENABLED */

  /* Preallocated buffer */
  uint8_t preallocated_buffer[CRYPTO_BUFFER_SIZE];
  /* ECC context */
  EC_stt              EC_ctx;
  /* structure to store the preallocated buffer for computation*/
  membuf_stt          Crypto_Buffer;
  /* public key */
  ECpoint_stt         *PubKey = NULL;

  /* Prepare the memory buffer structure */
  Crypto_Buffer.pmBuf =  preallocated_buffer;
  Crypto_Buffer.mUsed = 0;
  Crypto_Buffer.mSize = (uint16_t)sizeof(preallocated_buffer);
 
  /* Build ECDSA context */
  STS_CHK(StatusCode, BuildContext(handle, &EC_ctx));

  /* Init the Elliptic Curve, passing the required memory */
  STS_CHK(StatusCode, ECCinitEC(&EC_ctx, &Crypto_Buffer));

  /* Allocate a point */
  STS_CHK(StatusCode, ECCinitPoint(&PubKey, &EC_ctx, &Crypto_Buffer));

  /* Generate key pair through slot */
  STS_CHK(StatusCode, GenerateEphemeralKeyPair(handle, &EC_ctx, &PubKey, &Crypto_Buffer));

  /* Generate & compare both secrets */
  STS_CHK(StatusCode, ComputeSharedSecret(handle, &EC_ctx, &PubKey, &Crypto_Buffer));

  /* Free memory */
  STS_CHK(StatusCode, ECCfreePoint(&PubKey, &Crypto_Buffer));
  STS_CHK(StatusCode, ECCfreeEC(&EC_ctx, &Crypto_Buffer));

  return StatusCode;
}

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
