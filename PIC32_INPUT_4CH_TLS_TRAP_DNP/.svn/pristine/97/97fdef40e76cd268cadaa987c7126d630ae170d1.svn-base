/* client-tcp.c
 *
 * Copyright (C) 2006-2015 wolfSSL Inc.
 *
 * This file is part of wolfSSL. (formerly known as CyaSSL)
 *
 * wolfSSL is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * wolfSSL is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301, USA
 */

#include    <wolfssl/ssl.h>          /* wolfSSL security library */
#include    <wolfssl/wolfcrypt/error-crypt.h>
#include "TCPIPConfig.h" 

#include "TCPIP_Stack/TCPIP.h"
#include "application.h"
#include "main.h"

static IP_ADDR SMTPServer;

/*
 * command line argumentCount and argumentValues
 */
BOOL tls_main(void)
{
    WOLFSSL_CTX* ctx;
    WOLFSSL*     ssl;    /* create WOLFSSL object */
    int         ret = 0;
    
    wolfSSL_Init();      /* initialize wolfSSL */
    /* wolfSSL_Debugging_ON(); */
    BYTE socket;

    socket = TCPOpen(SMTPServer.Val, TCP_OPEN_IP_ADDRESS, SMTPClient.ServerPort, TCP_PURPOSE_DEFAULT);
    
    /* create and initiLize WOLFSSL_CTX structure */
    if ((ctx = wolfSSL_CTX_new(wolfTLSv1_2_client_method())) == NULL) 
    {
         return FALSE;
    }
    
    //wolfSSL_SetIOSend(ctx,TCPPutROMString);
    //  ctx->CBIOSend = TLS_TCPPutString; will use this in int SendBuffered(WOLFSSL* ssl) in internal.c
    // 需要将TCPPutROMString()和TCPFlush()放入一个新模块中。
    //wolfSSL_SetIORecv(ctx, TCPGetArray);
    //  ctx->CBIORecv = TCPGetArray
    //wolfSSL_write(WOLFSSL* ssl, const void* data, int sz)  == TCPPutROMString;
    //wolfSSL_read()  before invoke this ,you should call  functions like TCPGetArray(MySocket, &i), 
    

    
    
    wolfSSL_CTX_set_cipher_list(ctx, "TLS_PSK_WITH_AES_128_CBC_SHA");
    
    if ((ssl = wolfSSL_new(ctx)) == NULL) {
        
        return FALSE;
    }
    
    wolfSSL_set_fd(ssl, socket);
    /* frees all data before client termination */
    wolfSSL_free(ssl);
    wolfSSL_CTX_free(ctx);
    wolfSSL_Cleanup();
    return TRUE;
}


void TLS_TCPPutString(TCP_SOCKET hTCP, ROM BYTE* data)
{
        TCPPutROMString(hTCP, data);
	TCPFlush(hTCP);
}


/***************
[Migrated from SourceForge forums]
josh12
(2009-06-12 02:19:40 UTC)
I use openSSL, it works well, but the code is too large, I had to change the lib, so CyaSSL.  When SSL_connrc(), return error is there any problem?  I have alredy used SSL_CTX_set_verify(ctx, SSL_VERIFY_NONE, 0);
josh12 
(2009-06-12 02:23:41 UTC)
here is my code:
method  = SSLv3_client_method();
ctx     = SSL_CTX_new(method);
printf("connect tcp\r\n");
tcp_connect(&sockfd, SMTP_IP, SMTP_PORT);
printf("connected tcp\r\n");
SSL_CTX_set_verify(ctx, SSL_VERIFY_NONE, 0);
ssl = SSL_new(ctx);
SSL_set_fd(ssl, sockfd);
if (SSL_connect(ssl) != SSL_SUCCESS) // see note at top of README /
       err_sys("SSL_connect failed");// if you're getting an error here  /
else
{
    printf("SSL connect OK!\r\n");
}

touska
(2009-06-12 02:39:40 UTC)
CyaSSL embedded SSL library can connect with gmail.  From the examples/client directory enter:
./client gmail.google.com 443
to see that it can.
Are you sure you're using the right IP address and port?  Are you using the right SSL version?  You should be using TLS unless you have a good reason not to.  Why are you using SMTP, that's not inherently SSL/TLS?  You what error are you getting from SSL_get_error()?
With these answers we should be able to figure out the problem.

josh12 
(2009-06-12 07:53:22 UTC)
It works well now,Thanks for your help


Hi,
I'm a very new to wolfSSL and I am trying to send an e-mail with a TLS connection to a gmail server. The return from wolfSSL_connect() is "mp_exptmod error state". I have no client certificates and have set SSL_VERIFY_NONE. Below is the trace output. Does any one know if this is a network transport error or a wolfSSL library configuration error?
Thanks in advance,
Adam.
Connecting to host: smtp.gmail.com
Resolved host address: 173.194.67.108
wolfSSL Entering SSL_library_init
wolfSSL Entering wolfSSL_Init
wolfSSL Entering WOLFSSL_CTX_new
wolfSSL Entering wolfSSL_CertManagerNew
wolfSSL Leaving WOLFSSL_CTX_new, return 0
wolfSSL Entering wolfSSL_CTX_set_verify
RXS:
220 smtp.gmail.com ESMTP v9sm3545903wjq.41 - gsmtp
RXE.
TXS:
EHLO PRIME
TXE.
RXS:
250-smtp.gmail.com at your service, [83.105.130.164]
250-SIZE 35882577
250-8BITMIME
250-STARTTLS
250-ENHANCEDSTATUSCODES
250-PIPELINING
250-CHUNKING
250 SMTPUTF8
RXE.
TXS:
STARTTLS
TXE.
RXS:
220 2.0.0 Ready to start TLS
RXE.
wolfSSL Entering SSL_new
wolfSSL Leaving SSL_new, return 0
wolfSSL Entering SSL_set_fd
wolfSSL Leaving SSL_set_fd, return 1
wolfSSL Entering SSL_connect()
growing output buffer
Shrinking output buffer
connect state: CLIENT_HELLO_SENT
growing input buffer
received record layer msg
wolfSSL Entering DoHandShakeMsg()
wolfSSL Entering DoHandShakeMsgType
processing server hello
wolfSSL Entering VerifyClientSuite
wolfSSL Leaving DoHandShakeMsgType(), return 0
wolfSSL Leaving DoHandShakeMsg(), return 0
growing input buffer
received record layer msg
wolfSSL Entering DoHandShakeMsg()
wolfSSL Entering DoHandShakeMsgType
processing certificate
Loading peer's cert chain
    Put another cert into chain
    Put another cert into chain
    Put another cert into chain
wolfSSL Entering GetExplicitVersion
wolfSSL Entering GetMyVersion
Got Cert Header
wolfSSL Entering GetAlgoId
Got Algo ID
Getting Cert Name
Getting Cert Name
Got Subject Name
wolfSSL Entering GetAlgoId
Got Key
Parsed Past Key
wolfSSL Entering DecodeCertExtensions
wolfSSL Entering DecodeAuthKeyId
wolfSSL Entering DecodeSubjKeyId
wolfSSL Entering DecodeBasicCaConstraint
wolfSSL Entering DecodeKeyUsage
wolfSSL Entering DecodeCrlDist
Certificate Policy extension not supported yet.
wolfSSL Entering GetAlgoId
Chain cert not verified by option, not adding as CA
wolfSSL Entering GetExplicitVersion
wolfSSL Entering GetMyVersion
Got Cert Header
wolfSSL Entering GetAlgoId
Got Algo ID
Getting Cert Name
Getting Cert Name
Got Subject Name
wolfSSL Entering GetAlgoId
Got Key
Parsed Past Key
wolfSSL Entering DecodeCertExtensions
wolfSSL Entering DecodeAuthKeyId
wolfSSL Entering DecodeSubjKeyId
wolfSSL Entering DecodeBasicCaConstraint
wolfSSL Entering DecodeKeyUsage
wolfSSL Entering DecodeCrlDist
wolfSSL Entering DecodeAuthInfo
Certificate Policy extension not supported yet.
wolfSSL Entering GetAlgoId
Chain cert not verified by option, not adding as CA
Verifying Peer's cert
wolfSSL Entering GetExplicitVersion
wolfSSL Entering GetMyVersion
Got Cert Header
wolfSSL Entering GetAlgoId
Got Algo ID
Getting Cert Name
Getting Cert Name
Got Subject Name
wolfSSL Entering GetAlgoId
Got Key
Parsed Past Key
wolfSSL Entering DecodeCertExtensions
wolfSSL Entering DecodeExtKeyUsage
wolfSSL Entering DecodeAltNames
wolfSSL Entering DecodeAuthInfo
wolfSSL Entering DecodeSubjKeyId
wolfSSL Entering DecodeBasicCaConstraint
wolfSSL Entering DecodeAuthKeyId
Certificate Policy extension not supported yet.
wolfSSL Entering DecodeCrlDist
wolfSSL Entering GetAlgoId
Verified Peer's cert
wolfSSL Leaving DoHandShakeMsgType(), return 0
wolfSSL Leaving DoHandShakeMsg(), return 0
received record layer msg
wolfSSL Entering DoHandShakeMsg()
wolfSSL Entering DoHandShakeMsgType
No KeyExchange required
processing server hello done
wolfSSL Leaving DoHandShakeMsgType(), return 0
wolfSSL Leaving DoHandShakeMsg(), return 0
connect state: HELLO_AGAIN
connect state: HELLO_AGAIN_REPLY
connect state: FIRST_REPLY_DONE
connect state: FIRST_REPLY_FIRST
wolfSSL error occured, error = -112
wolfSSL Entering SSL_get_error
wolfSSL Leaving SSL_get_error, return -112
wolfSSL Entering SSL_get_error
wolfSSL Leaving SSL_get_error, return -112
SSL Error "mp_exptmod error state"
**Error: SMTP_SSL_PROBLEM
wolfSSL Entering SSL_shutdown()
growing output buffer
Shrinking output buffer
wolfSSL Leaving SSL_shutdown(), return 2
wolfSSL Entering SSL_free
CTX ref count not 0 yet, no free
Shrinking input buffer
wolfSSL Leaving SSL_free, return 0
wolfSSL Entering SSL_CTX_free
CTX ref count down to 0, doing full free
wolfSSL Entering wolfSSL_CertManagerFree
wolfSSL Leaving SSL_CTX_free, return 0
**Error: Error sending e-mail.



The typical footprint size of wolfSSL with an embedded optimized compiler is around 60kB of Flash.  
The smallest embedded SSL build we have done to date is our "LeanPSK" build which came in at around 21kB of Flash.  
This was a very stripped down version of the library - supporting only TLS 1.2, pre-shared keys, and SHA256.

RAM usage is between 1-36kB per SSL/TLS session, as outlined in the attached Resource Use document.


reference:

http://www.freertos.org/FreeRTOS-Plus/WolfSSL/Using-SSL-TLS-in-a-client-site-application.shtml

******************/