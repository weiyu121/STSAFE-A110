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

#ifndef CERTWRITEEMBEDDED_H
#define CERTWRITEEMBEDDED

#include "stsafea_core.h"
#include "mbedtls/ecdsa.h"
#include "mbedtls/x509_crt.h"
#include "mbedtls/sha256.h"
#include "mbedtls/x509_csr.h"
#include "mbedtls/entropy.h"
#include "mbedtls/ctr_drbg.h"
#include "mbedtls/md.h"
#include "mbedtls/error.h"


int write_certificate( mbedtls_x509write_cert *crt, const char *output_file, int (*f_rng)(void *, unsigned char *, size_t), void *p_rng, unsigned char *cert_der, uint16_t *cert_der_length );

int32_t GenerateLeafCertificateUsingCA(StSafeA_Handle_t* handle, mbedtls_ecdsa_context* ctx, uint8_t *csr_buf, size_t *csr_size, uint8_t *se_serial, unsigned char *cert_der, uint16_t *cert_der_length);

#endif /* CERTWRITEEMBEDDED */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
