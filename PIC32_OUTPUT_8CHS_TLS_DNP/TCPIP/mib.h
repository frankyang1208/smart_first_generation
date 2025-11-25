/*******************************************************************
 * FileName: mib.h
 * Processor:       PIC18,PIC24E, PIC24F, PIC24H, dsPIC30F, dsPIC33F, dsPIC33E,PIC32
 * Compiler:        Microchip C18, C30, C32
 * This file was automatically generated on Mon Mar 02 2020 03:06:07
 * by mib2bib utility.
 * This file contains 'C' defines for dynamic OIDs and AgentID only.
 * Do not modify this file manually.
 * Include this file in your application source file that handles SNMP callbacks and TRAP.
 * 
 * Software License Agreement
 *
 * Copyright (C) 2012 Microchip Technology Inc.  All rights
 * reserved.
 *
 * Microchip licenses to you the right to use, modify, copy, and 
  * distribute: 
 * (i)  the Software when embedded on a Microchip microcontroller or 
 *      digital signal controller product ("Device") which is 
 *      integrated into Licensee's product; or 
 * (ii) ONLY the Software driver source files ENC28J60.c, ENC28J60.h,
 *		ENCX24J600.c and ENCX24J600.h ported to a non-Microchip device
 *		used in conjunction with a Microchip ethernet controller for
 *		the sole purpose of interfacing with the ethernet controller.
 *
 * You should refer to the license agreement accompanying this 
 * Software for additional information regarding your rights and 
 * obligations.
 *
 * THE SOFTWARE AND DOCUMENTATION ARE PROVIDED "AS IS" WITHOUT
 * WARRANTY OF ANY KIND, EITHER EXPRESS OR IMPLIED, INCLUDING WITHOUT
 * LIMITATION, ANY WARRANTY OF MERCHANTABILITY, FITNESS FOR A 
 * PARTICULAR PURPOSE, TITLE AND NON-INFRINGEMENT. IN NO EVENT SHALL
 * MICROCHIP BE LIABLE FOR ANY INCIDENTAL, SPECIAL, INDIRECT OR
 * CONSEQUENTIAL DAMAGES, LOST PROFITS OR LOST DATA, COST OF
 * PROCUREMENT OF SUBSTITUTE GOODS, TECHNOLOGY OR SERVICES, ANY CLAIMS
 * BY THIRD PARTIES (INCLUDING BUT NOT LIMITED TO ANY DEFENSE 
 * THEREOF), ANY CLAIMS FOR INDEMNITY OR CONTRIBUTION, OR OTHER 
 * SIMILAR COSTS, WHETHER ASSERTED ON THE BASIS OF CONTRACT, TORT
 * (INCLUDING NEGLIGENCE), BREACH OF WARRANTY, OR OTHERWISE.
 *
 *******************************************************************/
#define SYS_DESCR      100			//43.6.1.2.1.1.1 :  READONLY ASCII_STRING.
#define RLH      255		// This is an Agent ID for use in SNMPNotify() only.
#define SYS_UP_TIME      101			//43.6.1.2.1.1.3 :  READONLY TIME_TICKS.
#define SYS_CONTACT      102			//43.6.1.2.1.1.4 :  READONLY ASCII_STRING.
#define SYS_NAME      103			//43.6.1.2.1.1.5 :  READONLY ASCII_STRING.
#define SYS_LOCATION      104			//43.6.1.2.1.1.6 :  READONLY ASCII_STRING.
#define MAC      1			//43.6.1.4.1.38714.1.1.1 :  READONLY ASCII_STRING.
#define My_HostName      2			//43.6.1.4.1.38714.1.1.2 :  READWRITE ASCII_STRING.
#define EnableDHCP      3			//43.6.1.4.1.38714.1.1.3 :  READWRITE BYTE.
#define My_IP_Address      4			//43.6.1.4.1.38714.1.1.4 :  READWRITE IP_ADDRESS.
#define My_Gateway      5			//43.6.1.4.1.38714.1.1.5 :  READWRITE IP_ADDRESS.
#define Subnet_Mask      6			//43.6.1.4.1.38714.1.1.6 :  READWRITE IP_ADDRESS.
#define Primary_DNS      7			//43.6.1.4.1.38714.1.1.7 :  READWRITE IP_ADDRESS.
#define Secondary_DNS      8			//43.6.1.4.1.38714.1.1.8 :  READWRITE IP_ADDRESS.
#define EMAIL_SERVER      9			//43.6.1.4.1.38714.1.2.1 :  READWRITE ASCII_STRING.
#define EMAIL_SMTP_PORT      10			//43.6.1.4.1.38714.1.2.2 :  READWRITE DWORD.
#define EMAIL_ENABLESSL      11			//43.6.1.4.1.38714.1.2.3 :  READWRITE BYTE.
#define EMAIL_USENAME      12			//43.6.1.4.1.38714.1.2.4 :  READWRITE ASCII_STRING.
#define EMAIL_FROM      14			//43.6.1.4.1.38714.1.2.6 :  READWRITE ASCII_STRING.
#define EMAIL_TO      15			//43.6.1.4.1.38714.1.2.7 :  READWRITE ASCII_STRING.
#define EMAIL_CC      16			//43.6.1.4.1.38714.1.2.8 :  READWRITE ASCII_STRING.
#define EMAIL_EnableTEST      17			//43.6.1.4.1.38714.1.2.9 :  READWRITE BYTE.
#define SYNC      18			//43.6.1.4.1.38714.1.3.1 :  READWRITE BYTE.
#define NTP_SERVER      20			//43.6.1.4.1.38714.1.3.3 :  READWRITE ASCII_STRING.
#define NTP_PORT      21			//43.6.1.4.1.38714.1.3.4 :  READWRITE DWORD.
#define TIMEZONE      22			//43.6.1.4.1.38714.1.3.5 :  READWRITE BYTE.
#define DAYLIGHT      23			//43.6.1.4.1.38714.1.3.6 :  READWRITE BYTE.
#define SNMPPORT      24			//43.6.1.4.1.38714.1.4.1.1 :  READWRITE DWORD.
#define SNMPV2ENABLE      25			//43.6.1.4.1.38714.1.4.2.1 :  READWRITE BYTE.
#define READCOMM1      26			//43.6.1.4.1.38714.1.4.2.2 :  READWRITE ASCII_STRING.
#define READCOMM2      27			//43.6.1.4.1.38714.1.4.2.3 :  READWRITE ASCII_STRING.
#define WRITECOMM1      28			//43.6.1.4.1.38714.1.4.2.4 :  READWRITE ASCII_STRING.
#define WRITECOMM2      29			//43.6.1.4.1.38714.1.4.2.5 :  READWRITE ASCII_STRING.
#define SNMPV3ENABLE      30			//43.6.1.4.1.38714.1.4.3.1 :  READWRITE BYTE.
#define USMUSER      31			//43.6.1.4.1.38714.1.4.3.2 :  READWRITE ASCII_STRING.
#define SNMPV3AUTH      32			//43.6.1.4.1.38714.1.4.3.3 :  READWRITE BYTE.
#define AUTHKEY      33			//43.6.1.4.1.38714.1.4.3.4 :  READWRITE ASCII_STRING.
#define SNMPV3PRIV      34			//43.6.1.4.1.38714.1.4.3.5 :  READWRITE BYTE.
#define PRIVKEY      35			//43.6.1.4.1.38714.1.4.3.6 :  READWRITE ASCII_STRING.
#define ENGINE_ID      36			//43.6.1.4.1.38714.1.4.3.7 :  READONLY ASCII_STRING.
#define ENGINE_BOOT      37			//43.6.1.4.1.38714.1.4.3.8 :  READONLY DWORD.
#define ENGINE_TIME      38			//43.6.1.4.1.38714.1.4.3.9 :  READONLY DWORD.
#define ENGINE_MAX_MSG      39			//43.6.1.4.1.38714.1.4.3.10 :  READONLY WORD.
#define TRAP_RECEIVER_ENABLED      40			//43.6.1.4.1.38714.1.4.4.1 :  READWRITE BYTE.
#define TRAPPORT      41			//43.6.1.4.1.38714.1.4.4.2 :  READWRITE DWORD.
#define TRAP_RECEIVER_IP      42			//43.6.1.4.1.38714.1.4.4.3 :  READWRITE IP_ADDRESS.
#define TRAP_COMMUNITY      43			//43.6.1.4.1.38714.1.4.4.4 :  READWRITE ASCII_STRING.
#define TRAPPORT2      150			//43.6.1.4.1.38714.1.4.4.5 :  READWRITE DWORD.
#define TRAP_RECEIVER2_IP      151			//43.6.1.4.1.38714.1.4.4.6 :  READWRITE IP_ADDRESS.
#define TRAP_COMMUNITY2      152			//43.6.1.4.1.38714.1.4.4.7 :  READWRITE ASCII_STRING.
#define DNP_ENABLE      200			//43.6.1.4.1.38714.1.5.1 :  READWRITE BYTE.
#define DNP_UNSOL      201			//43.6.1.4.1.38714.1.5.2 :  READWRITE BYTE.
#define DNP_SYN      203			//43.6.1.4.1.38714.1.5.4 :  READWRITE BYTE.
#define DNP_CLA      204			//43.6.1.4.1.38714.1.5.5 :  READWRITE BYTE.
#define DNP_SADR      205			//43.6.1.4.1.38714.1.5.6 :  READWRITE WORD.
#define DNP_DADR      206			//43.6.1.4.1.38714.1.5.7 :  READWRITE WORD.
#define DNP_PORT      207			//43.6.1.4.1.38714.1.5.8 :  READWRITE DWORD.
#define DNP_TO      208			//43.6.1.4.1.38714.1.5.9 :  READWRITE WORD.
#define MODBUS      209			//43.6.1.4.1.38714.1.6.1 :  READWRITE BYTE.
#define MBPORT      210			//43.6.1.4.1.38714.1.6.2 :  READWRITE DWORD.
#define MBLEN      211			//43.6.1.4.1.38714.1.6.3 :  READWRITE BYTE.
#define MBADDR      212			//43.6.1.4.1.38714.1.6.4 :  READWRITE WORD.
#define MBLEN1      213			//43.6.1.4.1.38714.1.6.5 :  READWRITE BYTE.
#define MBADDR1      214			//43.6.1.4.1.38714.1.6.6 :  READWRITE WORD.
#define SYSRESET      215			//43.6.1.4.1.38714.1.7.1 :  READWRITE BYTE.
#define PRODUCT_NAME      44			//43.6.1.4.1.38714.4.1 :  READONLY ASCII_STRING.
#define PRODUCT_VERSION      45			//43.6.1.4.1.38714.4.2 :  READONLY ASCII_STRING.
#define VERSION_DATE      46			//43.6.1.4.1.38714.4.3 :  READONLY ASCII_STRING.
#define R1S      47			//43.6.1.4.1.38714.4.4.1.1 :  READONLY BYTE.
#define R1CTR      48			//43.6.1.4.1.38714.4.4.1.2 :  READWRITE BYTE.
#define R1EMI      49			//43.6.1.4.1.38714.4.4.1.3 :  READWRITE BYTE.
#define R1NAME      50			//43.6.1.4.1.38714.4.4.1.4 :  READWRITE ASCII_STRING.
#define R1DES      51			//43.6.1.4.1.38714.4.4.1.5 :  READWRITE ASCII_STRING.
#define R2S      52			//43.6.1.4.1.38714.4.4.2.1 :  READONLY BYTE.
#define R2CTR      53			//43.6.1.4.1.38714.4.4.2.2 :  READWRITE BYTE.
#define R2EMI      54			//43.6.1.4.1.38714.4.4.2.3 :  READWRITE BYTE.
#define R2NAME      55			//43.6.1.4.1.38714.4.4.2.4 :  READWRITE ASCII_STRING.
#define R2DES      56			//43.6.1.4.1.38714.4.4.2.5 :  READWRITE ASCII_STRING.
#define R3S      57			//43.6.1.4.1.38714.4.4.3.1 :  READONLY BYTE.
#define R3CTR      58			//43.6.1.4.1.38714.4.4.3.2 :  READWRITE BYTE.
#define R3EMI      59			//43.6.1.4.1.38714.4.4.3.3 :  READWRITE BYTE.
#define R3NAME      60			//43.6.1.4.1.38714.4.4.3.4 :  READWRITE ASCII_STRING.
#define R3DES      61			//43.6.1.4.1.38714.4.4.3.5 :  READWRITE ASCII_STRING.
#define R4S      62			//43.6.1.4.1.38714.4.4.4.1 :  READONLY BYTE.
#define R4CTR      63			//43.6.1.4.1.38714.4.4.4.2 :  READWRITE BYTE.
#define R4EMI      64			//43.6.1.4.1.38714.4.4.4.3 :  READWRITE BYTE.
#define R4NAME      65			//43.6.1.4.1.38714.4.4.4.4 :  READWRITE ASCII_STRING.
#define R4DES      66			//43.6.1.4.1.38714.4.4.4.5 :  READWRITE ASCII_STRING.
#define R5S      67			//43.6.1.4.1.38714.4.4.5.1 :  READONLY BYTE.
#define R5CTR      68			//43.6.1.4.1.38714.4.4.5.2 :  READWRITE BYTE.
#define R5EMI      69			//43.6.1.4.1.38714.4.4.5.3 :  READWRITE BYTE.
#define R5NAME      70			//43.6.1.4.1.38714.4.4.5.4 :  READWRITE ASCII_STRING.
#define R5DES      71			//43.6.1.4.1.38714.4.4.5.5 :  READWRITE ASCII_STRING.
#define R6S      72			//43.6.1.4.1.38714.4.4.6.1 :  READONLY BYTE.
#define R6CTR      73			//43.6.1.4.1.38714.4.4.6.2 :  READWRITE BYTE.
#define R6EMI      74			//43.6.1.4.1.38714.4.4.6.3 :  READWRITE BYTE.
#define R6NAME      75			//43.6.1.4.1.38714.4.4.6.4 :  READWRITE ASCII_STRING.
#define R6DES      76			//43.6.1.4.1.38714.4.4.6.5 :  READWRITE ASCII_STRING.
#define R7S      77			//43.6.1.4.1.38714.4.4.7.1 :  READONLY BYTE.
#define R7CTR      78			//43.6.1.4.1.38714.4.4.7.2 :  READWRITE BYTE.
#define R7EMI      79			//43.6.1.4.1.38714.4.4.7.3 :  READWRITE BYTE.
#define R7NAME      80			//43.6.1.4.1.38714.4.4.7.4 :  READWRITE ASCII_STRING.
#define R7DES      81			//43.6.1.4.1.38714.4.4.7.5 :  READWRITE ASCII_STRING.
#define R8S      82			//43.6.1.4.1.38714.4.4.8.1 :  READONLY BYTE.
#define R8CTR      83			//43.6.1.4.1.38714.4.4.8.2 :  READWRITE BYTE.
#define R8EMI      84			//43.6.1.4.1.38714.4.4.8.3 :  READWRITE BYTE.
#define R8NAME      85			//43.6.1.4.1.38714.4.4.8.4 :  READWRITE ASCII_STRING.
#define R8DES      86			//43.6.1.4.1.38714.4.4.8.5 :  READWRITE ASCII_STRING.
#define SYNEVENT      87			//43.6.1.4.1.38714.4.5.1 :  READWRITE BYTE.
#define MULTICAST      88			//43.6.1.4.1.38714.4.5.2 :  READWRITE BYTE.
#define Uni_IP1      89			//43.6.1.4.1.38714.4.5.3.1 :  READWRITE IP_ADDRESS.
#define UniPort1      90			//43.6.1.4.1.38714.4.5.3.2 :  READWRITE DWORD.
#define UniState1      91			//43.6.1.4.1.38714.4.5.3.3 :  READONLY BYTE.
#define Multi_IP      92			//43.6.1.4.1.38714.4.5.4.1 :  READWRITE IP_ADDRESS.
#define MultiPort      93			//43.6.1.4.1.38714.4.5.4.2 :  READWRITE DWORD.
#define MultiState      94			//43.6.1.4.1.38714.4.5.4.3 :  READONLY BYTE.
#define ENABLE_LINKALARM      95			//43.6.1.4.1.38714.4.5.5.1 :  READWRITE BYTE.
#define RETAN_RELAY      96			//43.6.1.4.1.38714.4.5.5.2 :  READWRITE BYTE.
#define RELAYNotify      127			//43.6.1.4.1.38714.4.6 :  READONLY BYTE.
