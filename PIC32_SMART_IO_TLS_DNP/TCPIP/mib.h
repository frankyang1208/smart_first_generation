/*******************************************************************
 * FileName: mib.h
 * Processor:       PIC18,PIC24E, PIC24F, PIC24H, dsPIC30F, dsPIC33F, dsPIC33E,PIC32
 * Compiler:        Microchip C18, C30, C32
 * This file was automatically generated on Tue Mar 03 2020 01:02:19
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
#define SYS_DESCR      200			//43.6.1.2.1.1.1 :  READONLY ASCII_STRING.
#define RLH      255		// This is an Agent ID for use in SNMPNotify() only.
#define SYS_UP_TIME      201			//43.6.1.2.1.1.3 :  READONLY TIME_TICKS.
#define SYS_CONTACT      202			//43.6.1.2.1.1.4 :  READONLY ASCII_STRING.
#define SYS_NAME      203			//43.6.1.2.1.1.5 :  READONLY ASCII_STRING.
#define SYS_LOCATION      204			//43.6.1.2.1.1.6 :  READONLY ASCII_STRING.
#define MAC      1			//43.6.1.4.1.38714.1.1.1 :  READONLY ASCII_STRING.
#define MY_HOSTNAME      2			//43.6.1.4.1.38714.1.1.2 :  READWRITE ASCII_STRING.
#define ENABLEDHCP      3			//43.6.1.4.1.38714.1.1.3 :  READWRITE BYTE.
#define MY_IP_ADDRESS      4			//43.6.1.4.1.38714.1.1.4 :  READWRITE IP_ADDRESS.
#define MY_GATEWAY      5			//43.6.1.4.1.38714.1.1.5 :  READWRITE IP_ADDRESS.
#define SUBNET_MASK      6			//43.6.1.4.1.38714.1.1.6 :  READWRITE IP_ADDRESS.
#define PRIMARY_DNS      7			//43.6.1.4.1.38714.1.1.7 :  READWRITE IP_ADDRESS.
#define SECONDARY_DNS      8			//43.6.1.4.1.38714.1.1.8 :  READWRITE IP_ADDRESS.
#define EMAIL_SERVER      10			//43.6.1.4.1.38714.1.2.1 :  READWRITE ASCII_STRING.
#define EMAIL_SMTP_PORT      11			//43.6.1.4.1.38714.1.2.2 :  READWRITE DWORD.
#define EMAIL_ENABLESSL      12			//43.6.1.4.1.38714.1.2.3 :  READWRITE BYTE.
#define EMAIL_USENAME      13			//43.6.1.4.1.38714.1.2.4 :  READWRITE ASCII_STRING.
#define EMAIL_FROM      15			//43.6.1.4.1.38714.1.2.6 :  READWRITE ASCII_STRING.
#define EMAIL_TO      16			//43.6.1.4.1.38714.1.2.7 :  READWRITE ASCII_STRING.
#define EMAIL_CC      17			//43.6.1.4.1.38714.1.2.8 :  READWRITE ASCII_STRING.
#define EMAIL_ENABLETEST      18			//43.6.1.4.1.38714.1.2.9 :  READWRITE BYTE.
#define SYNC      20			//43.6.1.4.1.38714.1.3.1 :  READWRITE BYTE.
#define CALENDAR      21			//43.6.1.4.1.38714.1.3.2 :  READWRITE ASCII_STRING.
#define NTP_SERVER      22			//43.6.1.4.1.38714.1.3.3 :  READWRITE ASCII_STRING.
#define NTP_PORT      23			//43.6.1.4.1.38714.1.3.4 :  READWRITE DWORD.
#define TIMEZONE      24			//43.6.1.4.1.38714.1.3.5 :  READWRITE BYTE.
#define DAYLIGHT      25			//43.6.1.4.1.38714.1.3.6 :  READWRITE BYTE.
#define SNMPPORT      26			//43.6.1.4.1.38714.1.4.1.1 :  READWRITE DWORD.
#define SNMPV2ENABLE      27			//43.6.1.4.1.38714.1.4.2.1 :  READWRITE BYTE.
#define READCOMM1      28			//43.6.1.4.1.38714.1.4.2.2 :  READWRITE ASCII_STRING.
#define READCOMM2      29			//43.6.1.4.1.38714.1.4.2.3 :  READWRITE ASCII_STRING.
#define WRITECOMM1      30			//43.6.1.4.1.38714.1.4.2.4 :  READWRITE ASCII_STRING.
#define WRITECOMM2      31			//43.6.1.4.1.38714.1.4.2.5 :  READWRITE ASCII_STRING.
#define SNMPV3ENABLE      32			//43.6.1.4.1.38714.1.4.3.1 :  READWRITE BYTE.
#define USMUSER      33			//43.6.1.4.1.38714.1.4.3.2 :  READWRITE ASCII_STRING.
#define SNMPV3AUTH      34			//43.6.1.4.1.38714.1.4.3.3 :  READWRITE BYTE.
#define AUTHKEY      35			//43.6.1.4.1.38714.1.4.3.4 :  READWRITE ASCII_STRING.
#define SNMPV3PRIV      36			//43.6.1.4.1.38714.1.4.3.5 :  READWRITE BYTE.
#define PRIVKEY      37			//43.6.1.4.1.38714.1.4.3.6 :  READWRITE ASCII_STRING.
#define ENGINE_ID      38			//43.6.1.4.1.38714.1.4.3.7 :  READONLY ASCII_STRING.
#define ENGINE_BOOT      39			//43.6.1.4.1.38714.1.4.3.8 :  READONLY DWORD.
#define ENGINE_TIME      40			//43.6.1.4.1.38714.1.4.3.9 :  READONLY DWORD.
#define ENGINE_MAX_MSG      41			//43.6.1.4.1.38714.1.4.3.10 :  READONLY WORD.
#define TRAP_RECEIVER_ENABLED      42			//43.6.1.4.1.38714.1.4.4.1 :  READWRITE BYTE.
#define TRAPPORT      43			//43.6.1.4.1.38714.1.4.4.2 :  READWRITE DWORD.
#define TRAP_RECEIVER_IP      44			//43.6.1.4.1.38714.1.4.4.3 :  READWRITE IP_ADDRESS.
#define TRAP_COMMUNITY      45			//43.6.1.4.1.38714.1.4.4.4 :  READWRITE ASCII_STRING.
#define TRAPPORT2      46			//43.6.1.4.1.38714.1.4.4.5 :  READWRITE DWORD.
#define TRAP_RECEIVER2_IP      47			//43.6.1.4.1.38714.1.4.4.6 :  READWRITE IP_ADDRESS.
#define TRAP_COMMUNITY2      48			//43.6.1.4.1.38714.1.4.4.7 :  READWRITE ASCII_STRING.
#define DNP_ENABLE      50			//43.6.1.4.1.38714.1.5.1 :  READWRITE BYTE.
#define DNP_UNSOL      51			//43.6.1.4.1.38714.1.5.2 :  READWRITE BYTE.
#define DNP_SYN      53			//43.6.1.4.1.38714.1.5.4 :  READWRITE BYTE.
#define DNP_CLA      54			//43.6.1.4.1.38714.1.5.5 :  READWRITE BYTE.
#define DNP_SADR      55			//43.6.1.4.1.38714.1.5.6 :  READWRITE WORD.
#define DNP_DADR      56			//43.6.1.4.1.38714.1.5.7 :  READWRITE WORD.
#define DNP_PORT      57			//43.6.1.4.1.38714.1.5.8 :  READWRITE DWORD.
#define DNP_TO      58			//43.6.1.4.1.38714.1.5.9 :  READWRITE WORD.
#define MODBUS      59			//43.6.1.4.1.38714.1.6.1 :  READWRITE BYTE.
#define MBPORT      60			//43.6.1.4.1.38714.1.6.2 :  READWRITE DWORD.
#define MBLEN      61			//43.6.1.4.1.38714.1.6.3 :  READWRITE BYTE.
#define MBADDR      120			//43.6.1.4.1.38714.1.6.4 :  READWRITE WORD.
#define MBLEN1      121			//43.6.1.4.1.38714.1.6.5 :  READWRITE BYTE.
#define MBADDR1      122			//43.6.1.4.1.38714.1.6.6 :  READWRITE WORD.
#define MBLEN2      123			//43.6.1.4.1.38714.1.6.7 :  READWRITE BYTE.
#define MBADDR2      124			//43.6.1.4.1.38714.1.6.8 :  READWRITE WORD.
#define SYSRESET      62			//43.6.1.4.1.38714.1.7.1 :  READWRITE BYTE.
#define PRODUCT_NAME      63			//43.6.1.4.1.38714.5.1 :  READONLY ASCII_STRING.
#define PRODUCT_VERSION      64			//43.6.1.4.1.38714.5.2 :  READONLY ASCII_STRING.
#define VERSION_DATE      65			//43.6.1.4.1.38714.5.3 :  READONLY ASCII_STRING.
#define R1S      66			//43.6.1.4.1.38714.5.4.1.1 :  READONLY BYTE.
#define R1CTR      67			//43.6.1.4.1.38714.5.4.1.2 :  READWRITE BYTE.
#define R1EMI      68			//43.6.1.4.1.38714.5.4.1.3 :  READWRITE BYTE.
#define R1NAME      69			//43.6.1.4.1.38714.5.4.1.4 :  READWRITE ASCII_STRING.
#define R1DES      70			//43.6.1.4.1.38714.5.4.1.5 :  READWRITE ASCII_STRING.
#define R2S      71			//43.6.1.4.1.38714.5.4.2.1 :  READONLY BYTE.
#define R2CTR      72			//43.6.1.4.1.38714.5.4.2.2 :  READWRITE BYTE.
#define R2EMI      73			//43.6.1.4.1.38714.5.4.2.3 :  READWRITE BYTE.
#define R2NAME      74			//43.6.1.4.1.38714.5.4.2.4 :  READWRITE ASCII_STRING.
#define R2DES      75			//43.6.1.4.1.38714.5.4.2.5 :  READWRITE ASCII_STRING.
#define R3S      76			//43.6.1.4.1.38714.5.4.3.1 :  READONLY BYTE.
#define R3CTR      77			//43.6.1.4.1.38714.5.4.3.2 :  READWRITE BYTE.
#define R3EMI      78			//43.6.1.4.1.38714.5.4.3.3 :  READWRITE BYTE.
#define R3NAME      79			//43.6.1.4.1.38714.5.4.3.4 :  READWRITE ASCII_STRING.
#define R3DES      80			//43.6.1.4.1.38714.5.4.3.5 :  READWRITE ASCII_STRING.
#define R4S      81			//43.6.1.4.1.38714.5.4.4.1 :  READONLY BYTE.
#define R4CTR      82			//43.6.1.4.1.38714.5.4.4.2 :  READWRITE BYTE.
#define R4EMI      83			//43.6.1.4.1.38714.5.4.4.3 :  READWRITE BYTE.
#define R4NAME      84			//43.6.1.4.1.38714.5.4.4.4 :  READWRITE ASCII_STRING.
#define R4DES      85			//43.6.1.4.1.38714.5.4.4.5 :  READWRITE ASCII_STRING.
#define INPUT1S      89			//43.6.1.4.1.38714.5.5.1 :  READONLY BYTE.
#define INPUT2S      90			//43.6.1.4.1.38714.5.5.2 :  READONLY BYTE.
#define INPUT3S      91			//43.6.1.4.1.38714.5.5.3 :  READONLY BYTE.
#define INPUT4S      92			//43.6.1.4.1.38714.5.5.4 :  READONLY BYTE.
#define NO1EMAIL      93			//43.6.1.4.1.38714.5.6.1.1 :  READWRITE BYTE.
#define NO1SUB      94			//43.6.1.4.1.38714.5.6.1.2 :  READWRITE ASCII_STRING.
#define NO1REV      95			//43.6.1.4.1.38714.5.6.1.3 :  READWRITE BYTE.
#define NO1COMMENT      96			//43.6.1.4.1.38714.5.6.1.4 :  READWRITE ASCII_STRING.
#define NO2EMAIL      97			//43.6.1.4.1.38714.5.6.2.1 :  READWRITE BYTE.
#define NO2SUB      98			//43.6.1.4.1.38714.5.6.2.2 :  READWRITE ASCII_STRING.
#define NO2REV      99			//43.6.1.4.1.38714.5.6.2.3 :  READWRITE BYTE.
#define NO2COMMENT      100			//43.6.1.4.1.38714.5.6.2.4 :  READWRITE ASCII_STRING.
#define NO3EMAIL      101			//43.6.1.4.1.38714.5.6.3.1 :  READWRITE BYTE.
#define NO3SUB      102			//43.6.1.4.1.38714.5.6.3.2 :  READWRITE ASCII_STRING.
#define NO3REV      103			//43.6.1.4.1.38714.5.6.3.3 :  READWRITE BYTE.
#define NO3COMMENT      104			//43.6.1.4.1.38714.5.6.3.4 :  READWRITE ASCII_STRING.
#define NO4EMAIL      105			//43.6.1.4.1.38714.5.6.4.1 :  READWRITE BYTE.
#define NO4SUB      106			//43.6.1.4.1.38714.5.6.4.2 :  READWRITE ASCII_STRING.
#define NO4REV      107			//43.6.1.4.1.38714.5.6.4.3 :  READWRITE BYTE.
#define NO4COMMENT      108			//43.6.1.4.1.38714.5.6.4.4 :  READWRITE ASCII_STRING.
#define UNI_IP1      109			//43.6.1.4.1.38714.5.7.1 :  READWRITE IP_ADDRESS.
#define UNIPORT1      110			//43.6.1.4.1.38714.5.7.2 :  READWRITE DWORD.
#define OUTPUTCONN      111			//43.6.1.4.1.38714.5.7.3 :  READONLY BYTE.
#define ENABLE_LINKALARM      112			//43.6.1.4.1.38714.5.7.4 :  READWRITE BYTE.
#define RETAN_RELAY      113			//43.6.1.4.1.38714.5.7.5 :  READWRITE BYTE.
#define IONotify      130			//43.6.1.4.1.38714.5.8 :  READWRITE BYTE.
