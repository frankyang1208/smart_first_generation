#
# Generated Makefile - do not edit!
#
# Edit the Makefile in the project folder instead (../Makefile). Each target
# has a -pre and a -post target defined where you can add customized code.
#
# This makefile implements configuration specific macros and targets.


# Include project Makefile
ifeq "${IGNORE_LOCAL}" "TRUE"
# do not include local makefile. User is passing all local related variables already
else
include Makefile
# Include makefile containing local settings
ifeq "$(wildcard nbproject/Makefile-local-default.mk)" "nbproject/Makefile-local-default.mk"
include nbproject/Makefile-local-default.mk
endif
endif

# Environment
MKDIR=gnumkdir -p
RM=rm -f 
MV=mv 
CP=cp 

# Macros
CND_CONF=default
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
IMAGE_TYPE=debug
OUTPUT_SUFFIX=elf
DEBUGGABLE_SUFFIX=elf
FINAL_IMAGE=dist/${CND_CONF}/${IMAGE_TYPE}/PIC32_OUTPUT_8CH_TLS_DNP.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}
else
IMAGE_TYPE=production
OUTPUT_SUFFIX=hex
DEBUGGABLE_SUFFIX=elf
FINAL_IMAGE=dist/${CND_CONF}/${IMAGE_TYPE}/PIC32_OUTPUT_8CH_TLS_DNP.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}
endif

ifeq ($(COMPARE_BUILD), true)
COMPARISON_BUILD=
else
COMPARISON_BUILD=
endif

ifdef SUB_IMAGE_ADDRESS

else
SUB_IMAGE_ADDRESS_COMMAND=
endif

# Object Directory
OBJECTDIR=build/${CND_CONF}/${IMAGE_TYPE}

# Distribution Directory
DISTDIR=dist/${CND_CONF}/${IMAGE_TYPE}

# Source Files Quoted if spaced
SOURCEFILES_QUOTED_IF_SPACED=../../Microchip/TCPIP_Stack/Announce.c ../../Microchip/TCPIP_Stack/ARCFOUR.c ../../Microchip/TCPIP_Stack/ARP.c ../../Microchip/TCPIP_Stack/AutoIP.c ../../Microchip/TCPIP_Stack/BerkeleyAPI.c ../../Microchip/TCPIP_Stack/BigInt.c ../../Microchip/TCPIP_Stack/BigInt_helper_PIC32.S ../../Microchip/TCPIP_Stack/Delay.c ../../Microchip/TCPIP_Stack/DHCP.c ../../Microchip/TCPIP_Stack/DHCPs.c ../../Microchip/TCPIP_Stack/DNS.c ../../Microchip/TCPIP_Stack/DNSs.c ../../Microchip/TCPIP_Stack/DynDNS.c ../../Microchip/TCPIP_Stack/ENC28J60.c ../../Microchip/TCPIP_Stack/ENCX24J600.c ../../Microchip/TCPIP_Stack/FileSystem.c ../../Microchip/TCPIP_Stack/FTP.c ../../Microchip/TCPIP_Stack/Hashes.c ../../Microchip/TCPIP_Stack/Helpers.c ../../Microchip/TCPIP_Stack/HTTP2.c ../../Microchip/TCPIP_Stack/ICMP.c ../../Microchip/TCPIP_Stack/IGMPV2.c ../../Microchip/TCPIP_Stack/IP.c ../../Microchip/TCPIP_Stack/MODBUSTCPServer.c ../../Microchip/TCPIP_Stack/MPFS2.c ../../Microchip/TCPIP_Stack/NBNS.c ../../Microchip/TCPIP_Stack/Random.c ../../Microchip/TCPIP_Stack/Reboot.c ../../Microchip/TCPIP_Stack/RSA.c ../../Microchip/TCPIP_Stack/SMTP.c ../../Microchip/TCPIP_Stack/SNMP.c ../../Microchip/TCPIP_Stack/SNMPv3.c ../../Microchip/TCPIP_Stack/SNMPv3USM.c ../../Microchip/TCPIP_Stack/SNTP.c ../../Microchip/TCPIP_Stack/SPIEEPROM.c ../../Microchip/TCPIP_Stack/SSL.c ../../Microchip/TCPIP_Stack/StackTsk.c ../../Microchip/TCPIP_Stack/TCP.c ../../Microchip/TCPIP_Stack/Telnet.c ../../Microchip/TCPIP_Stack/TFTPc.c ../../Microchip/TCPIP_Stack/Tick.c ../../Microchip/TCPIP_Stack/UDP.c ../../Microchip/TCPIP_Stack/dnpv3.c ../../wolfssl-3.7.0/wolfcrypt/src/aes.c ../../wolfssl-3.7.0/wolfcrypt/src/arc4.c ../../wolfssl-3.7.0/wolfcrypt/src/asm.c ../../wolfssl-3.7.0/wolfcrypt/src/asn.c ../../wolfssl-3.7.0/wolfcrypt/src/blake2b.c ../../wolfssl-3.7.0/wolfcrypt/src/camellia.c ../../wolfssl-3.7.0/wolfcrypt/src/chacha.c ../../wolfssl-3.7.0/wolfcrypt/src/chacha20_poly1305.c ../../wolfssl-3.7.0/wolfcrypt/src/coding.c ../../wolfssl-3.7.0/wolfcrypt/src/compress.c ../../wolfssl-3.7.0/wolfcrypt/src/curve25519.c ../../wolfssl-3.7.0/wolfcrypt/src/des3.c ../../wolfssl-3.7.0/wolfcrypt/src/dh.c ../../wolfssl-3.7.0/wolfcrypt/src/dsa.c ../../wolfssl-3.7.0/wolfcrypt/src/ecc.c ../../wolfssl-3.7.0/wolfcrypt/src/ecc_fp.c ../../wolfssl-3.7.0/wolfcrypt/src/ed25519.c ../../wolfssl-3.7.0/wolfcrypt/src/error.c ../../wolfssl-3.7.0/wolfcrypt/src/fe_low_mem.c ../../wolfssl-3.7.0/wolfcrypt/src/fe_operations.c ../../wolfssl-3.7.0/wolfcrypt/src/ge_low_mem.c ../../wolfssl-3.7.0/wolfcrypt/src/ge_operations.c ../../wolfssl-3.7.0/wolfcrypt/src/hash.c ../../wolfssl-3.7.0/wolfcrypt/src/hc128.c ../../wolfssl-3.7.0/wolfcrypt/src/hmac.c ../../wolfssl-3.7.0/wolfcrypt/src/idea.c ../../wolfssl-3.7.0/wolfcrypt/src/integer.c ../../wolfssl-3.7.0/wolfcrypt/src/logging.c ../../wolfssl-3.7.0/wolfcrypt/src/md2.c ../../wolfssl-3.7.0/wolfcrypt/src/md4.c ../../wolfssl-3.7.0/wolfcrypt/src/md5.c ../../wolfssl-3.7.0/wolfcrypt/src/memory.c ../../wolfssl-3.7.0/wolfcrypt/src/misc.c ../../wolfssl-3.7.0/wolfcrypt/src/pkcs7.c ../../wolfssl-3.7.0/wolfcrypt/src/poly1305.c ../../wolfssl-3.7.0/wolfcrypt/src/pwdbased.c ../../wolfssl-3.7.0/wolfcrypt/src/rabbit.c ../../wolfssl-3.7.0/wolfcrypt/src/ripemd.c ../../wolfssl-3.7.0/wolfcrypt/src/sha.c ../../wolfssl-3.7.0/wolfcrypt/src/sha256.c ../../wolfssl-3.7.0/wolfcrypt/src/sha512.c ../../wolfssl-3.7.0/wolfcrypt/src/srp.c ../../wolfssl-3.7.0/wolfcrypt/src/tfm.c ../../wolfssl-3.7.0/wolfcrypt/src/w_random.c ../../wolfssl-3.7.0/wolfcrypt/src/w_rsa.c ../../wolfssl-3.7.0/wolfcrypt/src/wc_encrypt.c ../../wolfssl-3.7.0/wolfcrypt/src/wc_port.c ../../wolfssl-3.7.0/src/crl.c ../../wolfssl-3.7.0/src/internal.c ../../wolfssl-3.7.0/src/io.c ../../wolfssl-3.7.0/src/keys.c ../../wolfssl-3.7.0/src/ocsp.c ../../wolfssl-3.7.0/src/sniffer.c ../../wolfssl-3.7.0/src/tls.c ../../wolfssl-3.7.0/src/w_ssl.c ../CustomHTTPApp.c ../CustomSNMPApp.c ../Main.c ../SMTPApp.c ../CustomSSLCert.c ../GenericTCPServer.c ../UDPMulticastServer.c

# Object Files Quoted if spaced
OBJECTFILES_QUOTED_IF_SPACED=${OBJECTDIR}/_ext/507866066/Announce.o ${OBJECTDIR}/_ext/507866066/ARCFOUR.o ${OBJECTDIR}/_ext/507866066/ARP.o ${OBJECTDIR}/_ext/507866066/AutoIP.o ${OBJECTDIR}/_ext/507866066/BerkeleyAPI.o ${OBJECTDIR}/_ext/507866066/BigInt.o ${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o ${OBJECTDIR}/_ext/507866066/Delay.o ${OBJECTDIR}/_ext/507866066/DHCP.o ${OBJECTDIR}/_ext/507866066/DHCPs.o ${OBJECTDIR}/_ext/507866066/DNS.o ${OBJECTDIR}/_ext/507866066/DNSs.o ${OBJECTDIR}/_ext/507866066/DynDNS.o ${OBJECTDIR}/_ext/507866066/ENC28J60.o ${OBJECTDIR}/_ext/507866066/ENCX24J600.o ${OBJECTDIR}/_ext/507866066/FileSystem.o ${OBJECTDIR}/_ext/507866066/FTP.o ${OBJECTDIR}/_ext/507866066/Hashes.o ${OBJECTDIR}/_ext/507866066/Helpers.o ${OBJECTDIR}/_ext/507866066/HTTP2.o ${OBJECTDIR}/_ext/507866066/ICMP.o ${OBJECTDIR}/_ext/507866066/IGMPV2.o ${OBJECTDIR}/_ext/507866066/IP.o ${OBJECTDIR}/_ext/507866066/MODBUSTCPServer.o ${OBJECTDIR}/_ext/507866066/MPFS2.o ${OBJECTDIR}/_ext/507866066/NBNS.o ${OBJECTDIR}/_ext/507866066/Random.o ${OBJECTDIR}/_ext/507866066/Reboot.o ${OBJECTDIR}/_ext/507866066/RSA.o ${OBJECTDIR}/_ext/507866066/SMTP.o ${OBJECTDIR}/_ext/507866066/SNMP.o ${OBJECTDIR}/_ext/507866066/SNMPv3.o ${OBJECTDIR}/_ext/507866066/SNMPv3USM.o ${OBJECTDIR}/_ext/507866066/SNTP.o ${OBJECTDIR}/_ext/507866066/SPIEEPROM.o ${OBJECTDIR}/_ext/507866066/SSL.o ${OBJECTDIR}/_ext/507866066/StackTsk.o ${OBJECTDIR}/_ext/507866066/TCP.o ${OBJECTDIR}/_ext/507866066/Telnet.o ${OBJECTDIR}/_ext/507866066/TFTPc.o ${OBJECTDIR}/_ext/507866066/Tick.o ${OBJECTDIR}/_ext/507866066/UDP.o ${OBJECTDIR}/_ext/507866066/dnpv3.o ${OBJECTDIR}/_ext/1236907501/aes.o ${OBJECTDIR}/_ext/1236907501/arc4.o ${OBJECTDIR}/_ext/1236907501/asm.o ${OBJECTDIR}/_ext/1236907501/asn.o ${OBJECTDIR}/_ext/1236907501/blake2b.o ${OBJECTDIR}/_ext/1236907501/camellia.o ${OBJECTDIR}/_ext/1236907501/chacha.o ${OBJECTDIR}/_ext/1236907501/chacha20_poly1305.o ${OBJECTDIR}/_ext/1236907501/coding.o ${OBJECTDIR}/_ext/1236907501/compress.o ${OBJECTDIR}/_ext/1236907501/curve25519.o ${OBJECTDIR}/_ext/1236907501/des3.o ${OBJECTDIR}/_ext/1236907501/dh.o ${OBJECTDIR}/_ext/1236907501/dsa.o ${OBJECTDIR}/_ext/1236907501/ecc.o ${OBJECTDIR}/_ext/1236907501/ecc_fp.o ${OBJECTDIR}/_ext/1236907501/ed25519.o ${OBJECTDIR}/_ext/1236907501/error.o ${OBJECTDIR}/_ext/1236907501/fe_low_mem.o ${OBJECTDIR}/_ext/1236907501/fe_operations.o ${OBJECTDIR}/_ext/1236907501/ge_low_mem.o ${OBJECTDIR}/_ext/1236907501/ge_operations.o ${OBJECTDIR}/_ext/1236907501/hash.o ${OBJECTDIR}/_ext/1236907501/hc128.o ${OBJECTDIR}/_ext/1236907501/hmac.o ${OBJECTDIR}/_ext/1236907501/idea.o ${OBJECTDIR}/_ext/1236907501/integer.o ${OBJECTDIR}/_ext/1236907501/logging.o ${OBJECTDIR}/_ext/1236907501/md2.o ${OBJECTDIR}/_ext/1236907501/md4.o ${OBJECTDIR}/_ext/1236907501/md5.o ${OBJECTDIR}/_ext/1236907501/memory.o ${OBJECTDIR}/_ext/1236907501/misc.o ${OBJECTDIR}/_ext/1236907501/pkcs7.o ${OBJECTDIR}/_ext/1236907501/poly1305.o ${OBJECTDIR}/_ext/1236907501/pwdbased.o ${OBJECTDIR}/_ext/1236907501/rabbit.o ${OBJECTDIR}/_ext/1236907501/ripemd.o ${OBJECTDIR}/_ext/1236907501/sha.o ${OBJECTDIR}/_ext/1236907501/sha256.o ${OBJECTDIR}/_ext/1236907501/sha512.o ${OBJECTDIR}/_ext/1236907501/srp.o ${OBJECTDIR}/_ext/1236907501/tfm.o ${OBJECTDIR}/_ext/1236907501/w_random.o ${OBJECTDIR}/_ext/1236907501/w_rsa.o ${OBJECTDIR}/_ext/1236907501/wc_encrypt.o ${OBJECTDIR}/_ext/1236907501/wc_port.o ${OBJECTDIR}/_ext/310630624/crl.o ${OBJECTDIR}/_ext/310630624/internal.o ${OBJECTDIR}/_ext/310630624/io.o ${OBJECTDIR}/_ext/310630624/keys.o ${OBJECTDIR}/_ext/310630624/ocsp.o ${OBJECTDIR}/_ext/310630624/sniffer.o ${OBJECTDIR}/_ext/310630624/tls.o ${OBJECTDIR}/_ext/310630624/w_ssl.o ${OBJECTDIR}/_ext/1472/CustomHTTPApp.o ${OBJECTDIR}/_ext/1472/CustomSNMPApp.o ${OBJECTDIR}/_ext/1472/Main.o ${OBJECTDIR}/_ext/1472/SMTPApp.o ${OBJECTDIR}/_ext/1472/CustomSSLCert.o ${OBJECTDIR}/_ext/1472/GenericTCPServer.o ${OBJECTDIR}/_ext/1472/UDPMulticastServer.o
POSSIBLE_DEPFILES=${OBJECTDIR}/_ext/507866066/Announce.o.d ${OBJECTDIR}/_ext/507866066/ARCFOUR.o.d ${OBJECTDIR}/_ext/507866066/ARP.o.d ${OBJECTDIR}/_ext/507866066/AutoIP.o.d ${OBJECTDIR}/_ext/507866066/BerkeleyAPI.o.d ${OBJECTDIR}/_ext/507866066/BigInt.o.d ${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o.d ${OBJECTDIR}/_ext/507866066/Delay.o.d ${OBJECTDIR}/_ext/507866066/DHCP.o.d ${OBJECTDIR}/_ext/507866066/DHCPs.o.d ${OBJECTDIR}/_ext/507866066/DNS.o.d ${OBJECTDIR}/_ext/507866066/DNSs.o.d ${OBJECTDIR}/_ext/507866066/DynDNS.o.d ${OBJECTDIR}/_ext/507866066/ENC28J60.o.d ${OBJECTDIR}/_ext/507866066/ENCX24J600.o.d ${OBJECTDIR}/_ext/507866066/FileSystem.o.d ${OBJECTDIR}/_ext/507866066/FTP.o.d ${OBJECTDIR}/_ext/507866066/Hashes.o.d ${OBJECTDIR}/_ext/507866066/Helpers.o.d ${OBJECTDIR}/_ext/507866066/HTTP2.o.d ${OBJECTDIR}/_ext/507866066/ICMP.o.d ${OBJECTDIR}/_ext/507866066/IGMPV2.o.d ${OBJECTDIR}/_ext/507866066/IP.o.d ${OBJECTDIR}/_ext/507866066/MODBUSTCPServer.o.d ${OBJECTDIR}/_ext/507866066/MPFS2.o.d ${OBJECTDIR}/_ext/507866066/NBNS.o.d ${OBJECTDIR}/_ext/507866066/Random.o.d ${OBJECTDIR}/_ext/507866066/Reboot.o.d ${OBJECTDIR}/_ext/507866066/RSA.o.d ${OBJECTDIR}/_ext/507866066/SMTP.o.d ${OBJECTDIR}/_ext/507866066/SNMP.o.d ${OBJECTDIR}/_ext/507866066/SNMPv3.o.d ${OBJECTDIR}/_ext/507866066/SNMPv3USM.o.d ${OBJECTDIR}/_ext/507866066/SNTP.o.d ${OBJECTDIR}/_ext/507866066/SPIEEPROM.o.d ${OBJECTDIR}/_ext/507866066/SSL.o.d ${OBJECTDIR}/_ext/507866066/StackTsk.o.d ${OBJECTDIR}/_ext/507866066/TCP.o.d ${OBJECTDIR}/_ext/507866066/Telnet.o.d ${OBJECTDIR}/_ext/507866066/TFTPc.o.d ${OBJECTDIR}/_ext/507866066/Tick.o.d ${OBJECTDIR}/_ext/507866066/UDP.o.d ${OBJECTDIR}/_ext/507866066/dnpv3.o.d ${OBJECTDIR}/_ext/1236907501/aes.o.d ${OBJECTDIR}/_ext/1236907501/arc4.o.d ${OBJECTDIR}/_ext/1236907501/asm.o.d ${OBJECTDIR}/_ext/1236907501/asn.o.d ${OBJECTDIR}/_ext/1236907501/blake2b.o.d ${OBJECTDIR}/_ext/1236907501/camellia.o.d ${OBJECTDIR}/_ext/1236907501/chacha.o.d ${OBJECTDIR}/_ext/1236907501/chacha20_poly1305.o.d ${OBJECTDIR}/_ext/1236907501/coding.o.d ${OBJECTDIR}/_ext/1236907501/compress.o.d ${OBJECTDIR}/_ext/1236907501/curve25519.o.d ${OBJECTDIR}/_ext/1236907501/des3.o.d ${OBJECTDIR}/_ext/1236907501/dh.o.d ${OBJECTDIR}/_ext/1236907501/dsa.o.d ${OBJECTDIR}/_ext/1236907501/ecc.o.d ${OBJECTDIR}/_ext/1236907501/ecc_fp.o.d ${OBJECTDIR}/_ext/1236907501/ed25519.o.d ${OBJECTDIR}/_ext/1236907501/error.o.d ${OBJECTDIR}/_ext/1236907501/fe_low_mem.o.d ${OBJECTDIR}/_ext/1236907501/fe_operations.o.d ${OBJECTDIR}/_ext/1236907501/ge_low_mem.o.d ${OBJECTDIR}/_ext/1236907501/ge_operations.o.d ${OBJECTDIR}/_ext/1236907501/hash.o.d ${OBJECTDIR}/_ext/1236907501/hc128.o.d ${OBJECTDIR}/_ext/1236907501/hmac.o.d ${OBJECTDIR}/_ext/1236907501/idea.o.d ${OBJECTDIR}/_ext/1236907501/integer.o.d ${OBJECTDIR}/_ext/1236907501/logging.o.d ${OBJECTDIR}/_ext/1236907501/md2.o.d ${OBJECTDIR}/_ext/1236907501/md4.o.d ${OBJECTDIR}/_ext/1236907501/md5.o.d ${OBJECTDIR}/_ext/1236907501/memory.o.d ${OBJECTDIR}/_ext/1236907501/misc.o.d ${OBJECTDIR}/_ext/1236907501/pkcs7.o.d ${OBJECTDIR}/_ext/1236907501/poly1305.o.d ${OBJECTDIR}/_ext/1236907501/pwdbased.o.d ${OBJECTDIR}/_ext/1236907501/rabbit.o.d ${OBJECTDIR}/_ext/1236907501/ripemd.o.d ${OBJECTDIR}/_ext/1236907501/sha.o.d ${OBJECTDIR}/_ext/1236907501/sha256.o.d ${OBJECTDIR}/_ext/1236907501/sha512.o.d ${OBJECTDIR}/_ext/1236907501/srp.o.d ${OBJECTDIR}/_ext/1236907501/tfm.o.d ${OBJECTDIR}/_ext/1236907501/w_random.o.d ${OBJECTDIR}/_ext/1236907501/w_rsa.o.d ${OBJECTDIR}/_ext/1236907501/wc_encrypt.o.d ${OBJECTDIR}/_ext/1236907501/wc_port.o.d ${OBJECTDIR}/_ext/310630624/crl.o.d ${OBJECTDIR}/_ext/310630624/internal.o.d ${OBJECTDIR}/_ext/310630624/io.o.d ${OBJECTDIR}/_ext/310630624/keys.o.d ${OBJECTDIR}/_ext/310630624/ocsp.o.d ${OBJECTDIR}/_ext/310630624/sniffer.o.d ${OBJECTDIR}/_ext/310630624/tls.o.d ${OBJECTDIR}/_ext/310630624/w_ssl.o.d ${OBJECTDIR}/_ext/1472/CustomHTTPApp.o.d ${OBJECTDIR}/_ext/1472/CustomSNMPApp.o.d ${OBJECTDIR}/_ext/1472/Main.o.d ${OBJECTDIR}/_ext/1472/SMTPApp.o.d ${OBJECTDIR}/_ext/1472/CustomSSLCert.o.d ${OBJECTDIR}/_ext/1472/GenericTCPServer.o.d ${OBJECTDIR}/_ext/1472/UDPMulticastServer.o.d

# Object Files
OBJECTFILES=${OBJECTDIR}/_ext/507866066/Announce.o ${OBJECTDIR}/_ext/507866066/ARCFOUR.o ${OBJECTDIR}/_ext/507866066/ARP.o ${OBJECTDIR}/_ext/507866066/AutoIP.o ${OBJECTDIR}/_ext/507866066/BerkeleyAPI.o ${OBJECTDIR}/_ext/507866066/BigInt.o ${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o ${OBJECTDIR}/_ext/507866066/Delay.o ${OBJECTDIR}/_ext/507866066/DHCP.o ${OBJECTDIR}/_ext/507866066/DHCPs.o ${OBJECTDIR}/_ext/507866066/DNS.o ${OBJECTDIR}/_ext/507866066/DNSs.o ${OBJECTDIR}/_ext/507866066/DynDNS.o ${OBJECTDIR}/_ext/507866066/ENC28J60.o ${OBJECTDIR}/_ext/507866066/ENCX24J600.o ${OBJECTDIR}/_ext/507866066/FileSystem.o ${OBJECTDIR}/_ext/507866066/FTP.o ${OBJECTDIR}/_ext/507866066/Hashes.o ${OBJECTDIR}/_ext/507866066/Helpers.o ${OBJECTDIR}/_ext/507866066/HTTP2.o ${OBJECTDIR}/_ext/507866066/ICMP.o ${OBJECTDIR}/_ext/507866066/IGMPV2.o ${OBJECTDIR}/_ext/507866066/IP.o ${OBJECTDIR}/_ext/507866066/MODBUSTCPServer.o ${OBJECTDIR}/_ext/507866066/MPFS2.o ${OBJECTDIR}/_ext/507866066/NBNS.o ${OBJECTDIR}/_ext/507866066/Random.o ${OBJECTDIR}/_ext/507866066/Reboot.o ${OBJECTDIR}/_ext/507866066/RSA.o ${OBJECTDIR}/_ext/507866066/SMTP.o ${OBJECTDIR}/_ext/507866066/SNMP.o ${OBJECTDIR}/_ext/507866066/SNMPv3.o ${OBJECTDIR}/_ext/507866066/SNMPv3USM.o ${OBJECTDIR}/_ext/507866066/SNTP.o ${OBJECTDIR}/_ext/507866066/SPIEEPROM.o ${OBJECTDIR}/_ext/507866066/SSL.o ${OBJECTDIR}/_ext/507866066/StackTsk.o ${OBJECTDIR}/_ext/507866066/TCP.o ${OBJECTDIR}/_ext/507866066/Telnet.o ${OBJECTDIR}/_ext/507866066/TFTPc.o ${OBJECTDIR}/_ext/507866066/Tick.o ${OBJECTDIR}/_ext/507866066/UDP.o ${OBJECTDIR}/_ext/507866066/dnpv3.o ${OBJECTDIR}/_ext/1236907501/aes.o ${OBJECTDIR}/_ext/1236907501/arc4.o ${OBJECTDIR}/_ext/1236907501/asm.o ${OBJECTDIR}/_ext/1236907501/asn.o ${OBJECTDIR}/_ext/1236907501/blake2b.o ${OBJECTDIR}/_ext/1236907501/camellia.o ${OBJECTDIR}/_ext/1236907501/chacha.o ${OBJECTDIR}/_ext/1236907501/chacha20_poly1305.o ${OBJECTDIR}/_ext/1236907501/coding.o ${OBJECTDIR}/_ext/1236907501/compress.o ${OBJECTDIR}/_ext/1236907501/curve25519.o ${OBJECTDIR}/_ext/1236907501/des3.o ${OBJECTDIR}/_ext/1236907501/dh.o ${OBJECTDIR}/_ext/1236907501/dsa.o ${OBJECTDIR}/_ext/1236907501/ecc.o ${OBJECTDIR}/_ext/1236907501/ecc_fp.o ${OBJECTDIR}/_ext/1236907501/ed25519.o ${OBJECTDIR}/_ext/1236907501/error.o ${OBJECTDIR}/_ext/1236907501/fe_low_mem.o ${OBJECTDIR}/_ext/1236907501/fe_operations.o ${OBJECTDIR}/_ext/1236907501/ge_low_mem.o ${OBJECTDIR}/_ext/1236907501/ge_operations.o ${OBJECTDIR}/_ext/1236907501/hash.o ${OBJECTDIR}/_ext/1236907501/hc128.o ${OBJECTDIR}/_ext/1236907501/hmac.o ${OBJECTDIR}/_ext/1236907501/idea.o ${OBJECTDIR}/_ext/1236907501/integer.o ${OBJECTDIR}/_ext/1236907501/logging.o ${OBJECTDIR}/_ext/1236907501/md2.o ${OBJECTDIR}/_ext/1236907501/md4.o ${OBJECTDIR}/_ext/1236907501/md5.o ${OBJECTDIR}/_ext/1236907501/memory.o ${OBJECTDIR}/_ext/1236907501/misc.o ${OBJECTDIR}/_ext/1236907501/pkcs7.o ${OBJECTDIR}/_ext/1236907501/poly1305.o ${OBJECTDIR}/_ext/1236907501/pwdbased.o ${OBJECTDIR}/_ext/1236907501/rabbit.o ${OBJECTDIR}/_ext/1236907501/ripemd.o ${OBJECTDIR}/_ext/1236907501/sha.o ${OBJECTDIR}/_ext/1236907501/sha256.o ${OBJECTDIR}/_ext/1236907501/sha512.o ${OBJECTDIR}/_ext/1236907501/srp.o ${OBJECTDIR}/_ext/1236907501/tfm.o ${OBJECTDIR}/_ext/1236907501/w_random.o ${OBJECTDIR}/_ext/1236907501/w_rsa.o ${OBJECTDIR}/_ext/1236907501/wc_encrypt.o ${OBJECTDIR}/_ext/1236907501/wc_port.o ${OBJECTDIR}/_ext/310630624/crl.o ${OBJECTDIR}/_ext/310630624/internal.o ${OBJECTDIR}/_ext/310630624/io.o ${OBJECTDIR}/_ext/310630624/keys.o ${OBJECTDIR}/_ext/310630624/ocsp.o ${OBJECTDIR}/_ext/310630624/sniffer.o ${OBJECTDIR}/_ext/310630624/tls.o ${OBJECTDIR}/_ext/310630624/w_ssl.o ${OBJECTDIR}/_ext/1472/CustomHTTPApp.o ${OBJECTDIR}/_ext/1472/CustomSNMPApp.o ${OBJECTDIR}/_ext/1472/Main.o ${OBJECTDIR}/_ext/1472/SMTPApp.o ${OBJECTDIR}/_ext/1472/CustomSSLCert.o ${OBJECTDIR}/_ext/1472/GenericTCPServer.o ${OBJECTDIR}/_ext/1472/UDPMulticastServer.o

# Source Files
SOURCEFILES=../../Microchip/TCPIP_Stack/Announce.c ../../Microchip/TCPIP_Stack/ARCFOUR.c ../../Microchip/TCPIP_Stack/ARP.c ../../Microchip/TCPIP_Stack/AutoIP.c ../../Microchip/TCPIP_Stack/BerkeleyAPI.c ../../Microchip/TCPIP_Stack/BigInt.c ../../Microchip/TCPIP_Stack/BigInt_helper_PIC32.S ../../Microchip/TCPIP_Stack/Delay.c ../../Microchip/TCPIP_Stack/DHCP.c ../../Microchip/TCPIP_Stack/DHCPs.c ../../Microchip/TCPIP_Stack/DNS.c ../../Microchip/TCPIP_Stack/DNSs.c ../../Microchip/TCPIP_Stack/DynDNS.c ../../Microchip/TCPIP_Stack/ENC28J60.c ../../Microchip/TCPIP_Stack/ENCX24J600.c ../../Microchip/TCPIP_Stack/FileSystem.c ../../Microchip/TCPIP_Stack/FTP.c ../../Microchip/TCPIP_Stack/Hashes.c ../../Microchip/TCPIP_Stack/Helpers.c ../../Microchip/TCPIP_Stack/HTTP2.c ../../Microchip/TCPIP_Stack/ICMP.c ../../Microchip/TCPIP_Stack/IGMPV2.c ../../Microchip/TCPIP_Stack/IP.c ../../Microchip/TCPIP_Stack/MODBUSTCPServer.c ../../Microchip/TCPIP_Stack/MPFS2.c ../../Microchip/TCPIP_Stack/NBNS.c ../../Microchip/TCPIP_Stack/Random.c ../../Microchip/TCPIP_Stack/Reboot.c ../../Microchip/TCPIP_Stack/RSA.c ../../Microchip/TCPIP_Stack/SMTP.c ../../Microchip/TCPIP_Stack/SNMP.c ../../Microchip/TCPIP_Stack/SNMPv3.c ../../Microchip/TCPIP_Stack/SNMPv3USM.c ../../Microchip/TCPIP_Stack/SNTP.c ../../Microchip/TCPIP_Stack/SPIEEPROM.c ../../Microchip/TCPIP_Stack/SSL.c ../../Microchip/TCPIP_Stack/StackTsk.c ../../Microchip/TCPIP_Stack/TCP.c ../../Microchip/TCPIP_Stack/Telnet.c ../../Microchip/TCPIP_Stack/TFTPc.c ../../Microchip/TCPIP_Stack/Tick.c ../../Microchip/TCPIP_Stack/UDP.c ../../Microchip/TCPIP_Stack/dnpv3.c ../../wolfssl-3.7.0/wolfcrypt/src/aes.c ../../wolfssl-3.7.0/wolfcrypt/src/arc4.c ../../wolfssl-3.7.0/wolfcrypt/src/asm.c ../../wolfssl-3.7.0/wolfcrypt/src/asn.c ../../wolfssl-3.7.0/wolfcrypt/src/blake2b.c ../../wolfssl-3.7.0/wolfcrypt/src/camellia.c ../../wolfssl-3.7.0/wolfcrypt/src/chacha.c ../../wolfssl-3.7.0/wolfcrypt/src/chacha20_poly1305.c ../../wolfssl-3.7.0/wolfcrypt/src/coding.c ../../wolfssl-3.7.0/wolfcrypt/src/compress.c ../../wolfssl-3.7.0/wolfcrypt/src/curve25519.c ../../wolfssl-3.7.0/wolfcrypt/src/des3.c ../../wolfssl-3.7.0/wolfcrypt/src/dh.c ../../wolfssl-3.7.0/wolfcrypt/src/dsa.c ../../wolfssl-3.7.0/wolfcrypt/src/ecc.c ../../wolfssl-3.7.0/wolfcrypt/src/ecc_fp.c ../../wolfssl-3.7.0/wolfcrypt/src/ed25519.c ../../wolfssl-3.7.0/wolfcrypt/src/error.c ../../wolfssl-3.7.0/wolfcrypt/src/fe_low_mem.c ../../wolfssl-3.7.0/wolfcrypt/src/fe_operations.c ../../wolfssl-3.7.0/wolfcrypt/src/ge_low_mem.c ../../wolfssl-3.7.0/wolfcrypt/src/ge_operations.c ../../wolfssl-3.7.0/wolfcrypt/src/hash.c ../../wolfssl-3.7.0/wolfcrypt/src/hc128.c ../../wolfssl-3.7.0/wolfcrypt/src/hmac.c ../../wolfssl-3.7.0/wolfcrypt/src/idea.c ../../wolfssl-3.7.0/wolfcrypt/src/integer.c ../../wolfssl-3.7.0/wolfcrypt/src/logging.c ../../wolfssl-3.7.0/wolfcrypt/src/md2.c ../../wolfssl-3.7.0/wolfcrypt/src/md4.c ../../wolfssl-3.7.0/wolfcrypt/src/md5.c ../../wolfssl-3.7.0/wolfcrypt/src/memory.c ../../wolfssl-3.7.0/wolfcrypt/src/misc.c ../../wolfssl-3.7.0/wolfcrypt/src/pkcs7.c ../../wolfssl-3.7.0/wolfcrypt/src/poly1305.c ../../wolfssl-3.7.0/wolfcrypt/src/pwdbased.c ../../wolfssl-3.7.0/wolfcrypt/src/rabbit.c ../../wolfssl-3.7.0/wolfcrypt/src/ripemd.c ../../wolfssl-3.7.0/wolfcrypt/src/sha.c ../../wolfssl-3.7.0/wolfcrypt/src/sha256.c ../../wolfssl-3.7.0/wolfcrypt/src/sha512.c ../../wolfssl-3.7.0/wolfcrypt/src/srp.c ../../wolfssl-3.7.0/wolfcrypt/src/tfm.c ../../wolfssl-3.7.0/wolfcrypt/src/w_random.c ../../wolfssl-3.7.0/wolfcrypt/src/w_rsa.c ../../wolfssl-3.7.0/wolfcrypt/src/wc_encrypt.c ../../wolfssl-3.7.0/wolfcrypt/src/wc_port.c ../../wolfssl-3.7.0/src/crl.c ../../wolfssl-3.7.0/src/internal.c ../../wolfssl-3.7.0/src/io.c ../../wolfssl-3.7.0/src/keys.c ../../wolfssl-3.7.0/src/ocsp.c ../../wolfssl-3.7.0/src/sniffer.c ../../wolfssl-3.7.0/src/tls.c ../../wolfssl-3.7.0/src/w_ssl.c ../CustomHTTPApp.c ../CustomSNMPApp.c ../Main.c ../SMTPApp.c ../CustomSSLCert.c ../GenericTCPServer.c ../UDPMulticastServer.c


CFLAGS=
ASFLAGS=
LDLIBSOPTIONS=

############# Tool locations ##########################################
# If you copy a project from one host to another, the path where the  #
# compiler is installed may be different.                             #
# If you open this project with MPLAB X in the new host, this         #
# makefile will be regenerated and the paths will be corrected.       #
#######################################################################
# fixDeps replaces a bunch of sed/cat/printf statements that slow down the build
FIXDEPS=fixDeps

.build-conf:  ${BUILD_SUBPROJECTS}
ifneq ($(INFORMATION_MESSAGE), )
	@echo $(INFORMATION_MESSAGE)
endif
	${MAKE}  -f nbproject/Makefile-default.mk dist/${CND_CONF}/${IMAGE_TYPE}/PIC32_OUTPUT_8CH_TLS_DNP.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}

MP_PROCESSOR_OPTION=32MX795F512L
MP_LINKER_FILE_OPTION=,--script="..\..\linker_scripts\app_32MX795F512L.ld"
# ------------------------------------------------------------------------------------
# Rules for buildStep: assemble
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
else
endif

# ------------------------------------------------------------------------------------
# Rules for buildStep: assembleWithPreprocess
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o: ../../Microchip/TCPIP_Stack/BigInt_helper_PIC32.S  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o.ok ${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o.err 
	@${RM} ${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o.d" "${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o.asm.d" -t $(SILENT)  -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_AS_PRE)  -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1 -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -MMD -MF "${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o.d"  -o ${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o ../../Microchip/TCPIP_Stack/BigInt_helper_PIC32.S  -Wa,--defsym=__MPLAB_BUILD=1$(MP_EXTRA_AS_POST),-MD="${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o.asm.d",--defsym=__ICD2RAM=1,--defsym=__MPLAB_DEBUG=1,--gdwarf-2,--defsym=__DEBUG=1,--defsym=__MPLAB_DEBUGGER_ICD3=1,-I"..",-I"."
	
else
${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o: ../../Microchip/TCPIP_Stack/BigInt_helper_PIC32.S  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o.ok ${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o.err 
	@${RM} ${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o.d" "${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o.asm.d" -t $(SILENT)  -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_AS_PRE)  -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -MMD -MF "${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o.d"  -o ${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o ../../Microchip/TCPIP_Stack/BigInt_helper_PIC32.S  -Wa,--defsym=__MPLAB_BUILD=1$(MP_EXTRA_AS_POST),-MD="${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o.asm.d",-I"..",-I"."
	
endif

# ------------------------------------------------------------------------------------
# Rules for buildStep: compile
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
${OBJECTDIR}/_ext/507866066/Announce.o: ../../Microchip/TCPIP_Stack/Announce.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/Announce.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/Announce.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/Announce.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/Announce.o.d" -o ${OBJECTDIR}/_ext/507866066/Announce.o ../../Microchip/TCPIP_Stack/Announce.c  
	
${OBJECTDIR}/_ext/507866066/ARCFOUR.o: ../../Microchip/TCPIP_Stack/ARCFOUR.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/ARCFOUR.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/ARCFOUR.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/ARCFOUR.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/ARCFOUR.o.d" -o ${OBJECTDIR}/_ext/507866066/ARCFOUR.o ../../Microchip/TCPIP_Stack/ARCFOUR.c  
	
${OBJECTDIR}/_ext/507866066/ARP.o: ../../Microchip/TCPIP_Stack/ARP.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/ARP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/ARP.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/ARP.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/ARP.o.d" -o ${OBJECTDIR}/_ext/507866066/ARP.o ../../Microchip/TCPIP_Stack/ARP.c  
	
${OBJECTDIR}/_ext/507866066/AutoIP.o: ../../Microchip/TCPIP_Stack/AutoIP.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/AutoIP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/AutoIP.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/AutoIP.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/AutoIP.o.d" -o ${OBJECTDIR}/_ext/507866066/AutoIP.o ../../Microchip/TCPIP_Stack/AutoIP.c  
	
${OBJECTDIR}/_ext/507866066/BerkeleyAPI.o: ../../Microchip/TCPIP_Stack/BerkeleyAPI.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/BerkeleyAPI.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/BerkeleyAPI.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/BerkeleyAPI.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/BerkeleyAPI.o.d" -o ${OBJECTDIR}/_ext/507866066/BerkeleyAPI.o ../../Microchip/TCPIP_Stack/BerkeleyAPI.c  
	
${OBJECTDIR}/_ext/507866066/BigInt.o: ../../Microchip/TCPIP_Stack/BigInt.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/BigInt.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/BigInt.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/BigInt.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/BigInt.o.d" -o ${OBJECTDIR}/_ext/507866066/BigInt.o ../../Microchip/TCPIP_Stack/BigInt.c  
	
${OBJECTDIR}/_ext/507866066/Delay.o: ../../Microchip/TCPIP_Stack/Delay.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/Delay.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/Delay.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/Delay.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/Delay.o.d" -o ${OBJECTDIR}/_ext/507866066/Delay.o ../../Microchip/TCPIP_Stack/Delay.c  
	
${OBJECTDIR}/_ext/507866066/DHCP.o: ../../Microchip/TCPIP_Stack/DHCP.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/DHCP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/DHCP.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/DHCP.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/DHCP.o.d" -o ${OBJECTDIR}/_ext/507866066/DHCP.o ../../Microchip/TCPIP_Stack/DHCP.c  
	
${OBJECTDIR}/_ext/507866066/DHCPs.o: ../../Microchip/TCPIP_Stack/DHCPs.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/DHCPs.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/DHCPs.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/DHCPs.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/DHCPs.o.d" -o ${OBJECTDIR}/_ext/507866066/DHCPs.o ../../Microchip/TCPIP_Stack/DHCPs.c  
	
${OBJECTDIR}/_ext/507866066/DNS.o: ../../Microchip/TCPIP_Stack/DNS.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/DNS.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/DNS.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/DNS.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MMD -MF "${OBJECTDIR}/_ext/507866066/DNS.o.d" -o ${OBJECTDIR}/_ext/507866066/DNS.o ../../Microchip/TCPIP_Stack/DNS.c  
	
${OBJECTDIR}/_ext/507866066/DNSs.o: ../../Microchip/TCPIP_Stack/DNSs.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/DNSs.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/DNSs.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/DNSs.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/DNSs.o.d" -o ${OBJECTDIR}/_ext/507866066/DNSs.o ../../Microchip/TCPIP_Stack/DNSs.c  
	
${OBJECTDIR}/_ext/507866066/DynDNS.o: ../../Microchip/TCPIP_Stack/DynDNS.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/DynDNS.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/DynDNS.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/DynDNS.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/DynDNS.o.d" -o ${OBJECTDIR}/_ext/507866066/DynDNS.o ../../Microchip/TCPIP_Stack/DynDNS.c  
	
${OBJECTDIR}/_ext/507866066/ENC28J60.o: ../../Microchip/TCPIP_Stack/ENC28J60.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/ENC28J60.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/ENC28J60.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/ENC28J60.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/ENC28J60.o.d" -o ${OBJECTDIR}/_ext/507866066/ENC28J60.o ../../Microchip/TCPIP_Stack/ENC28J60.c  
	
${OBJECTDIR}/_ext/507866066/ENCX24J600.o: ../../Microchip/TCPIP_Stack/ENCX24J600.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/ENCX24J600.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/ENCX24J600.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/ENCX24J600.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/ENCX24J600.o.d" -o ${OBJECTDIR}/_ext/507866066/ENCX24J600.o ../../Microchip/TCPIP_Stack/ENCX24J600.c  
	
${OBJECTDIR}/_ext/507866066/FileSystem.o: ../../Microchip/TCPIP_Stack/FileSystem.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/FileSystem.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/FileSystem.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/FileSystem.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/FileSystem.o.d" -o ${OBJECTDIR}/_ext/507866066/FileSystem.o ../../Microchip/TCPIP_Stack/FileSystem.c  
	
${OBJECTDIR}/_ext/507866066/FTP.o: ../../Microchip/TCPIP_Stack/FTP.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/FTP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/FTP.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/FTP.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/FTP.o.d" -o ${OBJECTDIR}/_ext/507866066/FTP.o ../../Microchip/TCPIP_Stack/FTP.c  
	
${OBJECTDIR}/_ext/507866066/Hashes.o: ../../Microchip/TCPIP_Stack/Hashes.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/Hashes.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/Hashes.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/Hashes.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/Hashes.o.d" -o ${OBJECTDIR}/_ext/507866066/Hashes.o ../../Microchip/TCPIP_Stack/Hashes.c  
	
${OBJECTDIR}/_ext/507866066/Helpers.o: ../../Microchip/TCPIP_Stack/Helpers.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/Helpers.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/Helpers.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/Helpers.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/Helpers.o.d" -o ${OBJECTDIR}/_ext/507866066/Helpers.o ../../Microchip/TCPIP_Stack/Helpers.c  
	
${OBJECTDIR}/_ext/507866066/HTTP2.o: ../../Microchip/TCPIP_Stack/HTTP2.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/HTTP2.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/HTTP2.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/HTTP2.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/HTTP2.o.d" -o ${OBJECTDIR}/_ext/507866066/HTTP2.o ../../Microchip/TCPIP_Stack/HTTP2.c  
	
${OBJECTDIR}/_ext/507866066/ICMP.o: ../../Microchip/TCPIP_Stack/ICMP.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/ICMP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/ICMP.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/ICMP.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/ICMP.o.d" -o ${OBJECTDIR}/_ext/507866066/ICMP.o ../../Microchip/TCPIP_Stack/ICMP.c  
	
${OBJECTDIR}/_ext/507866066/IGMPV2.o: ../../Microchip/TCPIP_Stack/IGMPV2.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/IGMPV2.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/IGMPV2.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/IGMPV2.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/IGMPV2.o.d" -o ${OBJECTDIR}/_ext/507866066/IGMPV2.o ../../Microchip/TCPIP_Stack/IGMPV2.c  
	
${OBJECTDIR}/_ext/507866066/IP.o: ../../Microchip/TCPIP_Stack/IP.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/IP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/IP.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/IP.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/IP.o.d" -o ${OBJECTDIR}/_ext/507866066/IP.o ../../Microchip/TCPIP_Stack/IP.c  
	
${OBJECTDIR}/_ext/507866066/MODBUSTCPServer.o: ../../Microchip/TCPIP_Stack/MODBUSTCPServer.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/MODBUSTCPServer.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/MODBUSTCPServer.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/MODBUSTCPServer.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MMD -MF "${OBJECTDIR}/_ext/507866066/MODBUSTCPServer.o.d" -o ${OBJECTDIR}/_ext/507866066/MODBUSTCPServer.o ../../Microchip/TCPIP_Stack/MODBUSTCPServer.c  
	
${OBJECTDIR}/_ext/507866066/MPFS2.o: ../../Microchip/TCPIP_Stack/MPFS2.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/MPFS2.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/MPFS2.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/MPFS2.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/MPFS2.o.d" -o ${OBJECTDIR}/_ext/507866066/MPFS2.o ../../Microchip/TCPIP_Stack/MPFS2.c  
	
${OBJECTDIR}/_ext/507866066/NBNS.o: ../../Microchip/TCPIP_Stack/NBNS.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/NBNS.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/NBNS.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/NBNS.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/NBNS.o.d" -o ${OBJECTDIR}/_ext/507866066/NBNS.o ../../Microchip/TCPIP_Stack/NBNS.c  
	
${OBJECTDIR}/_ext/507866066/Random.o: ../../Microchip/TCPIP_Stack/Random.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/Random.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/Random.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/Random.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/Random.o.d" -o ${OBJECTDIR}/_ext/507866066/Random.o ../../Microchip/TCPIP_Stack/Random.c  
	
${OBJECTDIR}/_ext/507866066/Reboot.o: ../../Microchip/TCPIP_Stack/Reboot.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/Reboot.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/Reboot.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/Reboot.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/Reboot.o.d" -o ${OBJECTDIR}/_ext/507866066/Reboot.o ../../Microchip/TCPIP_Stack/Reboot.c  
	
${OBJECTDIR}/_ext/507866066/RSA.o: ../../Microchip/TCPIP_Stack/RSA.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/RSA.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/RSA.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/RSA.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/RSA.o.d" -o ${OBJECTDIR}/_ext/507866066/RSA.o ../../Microchip/TCPIP_Stack/RSA.c  
	
${OBJECTDIR}/_ext/507866066/SMTP.o: ../../Microchip/TCPIP_Stack/SMTP.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/SMTP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/SMTP.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/SMTP.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/SMTP.o.d" -o ${OBJECTDIR}/_ext/507866066/SMTP.o ../../Microchip/TCPIP_Stack/SMTP.c  
	
${OBJECTDIR}/_ext/507866066/SNMP.o: ../../Microchip/TCPIP_Stack/SNMP.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/SNMP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/SNMP.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/SNMP.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/SNMP.o.d" -o ${OBJECTDIR}/_ext/507866066/SNMP.o ../../Microchip/TCPIP_Stack/SNMP.c  
	
${OBJECTDIR}/_ext/507866066/SNMPv3.o: ../../Microchip/TCPIP_Stack/SNMPv3.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/SNMPv3.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/SNMPv3.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/SNMPv3.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/SNMPv3.o.d" -o ${OBJECTDIR}/_ext/507866066/SNMPv3.o ../../Microchip/TCPIP_Stack/SNMPv3.c  
	
${OBJECTDIR}/_ext/507866066/SNMPv3USM.o: ../../Microchip/TCPIP_Stack/SNMPv3USM.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/SNMPv3USM.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/SNMPv3USM.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/SNMPv3USM.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/SNMPv3USM.o.d" -o ${OBJECTDIR}/_ext/507866066/SNMPv3USM.o ../../Microchip/TCPIP_Stack/SNMPv3USM.c  
	
${OBJECTDIR}/_ext/507866066/SNTP.o: ../../Microchip/TCPIP_Stack/SNTP.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/SNTP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/SNTP.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/SNTP.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/SNTP.o.d" -o ${OBJECTDIR}/_ext/507866066/SNTP.o ../../Microchip/TCPIP_Stack/SNTP.c  
	
${OBJECTDIR}/_ext/507866066/SPIEEPROM.o: ../../Microchip/TCPIP_Stack/SPIEEPROM.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/SPIEEPROM.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/SPIEEPROM.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/SPIEEPROM.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/SPIEEPROM.o.d" -o ${OBJECTDIR}/_ext/507866066/SPIEEPROM.o ../../Microchip/TCPIP_Stack/SPIEEPROM.c  
	
${OBJECTDIR}/_ext/507866066/SSL.o: ../../Microchip/TCPIP_Stack/SSL.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/SSL.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/SSL.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/SSL.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/SSL.o.d" -o ${OBJECTDIR}/_ext/507866066/SSL.o ../../Microchip/TCPIP_Stack/SSL.c  
	
${OBJECTDIR}/_ext/507866066/StackTsk.o: ../../Microchip/TCPIP_Stack/StackTsk.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/StackTsk.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/StackTsk.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/StackTsk.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/StackTsk.o.d" -o ${OBJECTDIR}/_ext/507866066/StackTsk.o ../../Microchip/TCPIP_Stack/StackTsk.c  
	
${OBJECTDIR}/_ext/507866066/TCP.o: ../../Microchip/TCPIP_Stack/TCP.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/TCP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/TCP.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/TCP.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/TCP.o.d" -o ${OBJECTDIR}/_ext/507866066/TCP.o ../../Microchip/TCPIP_Stack/TCP.c  
	
${OBJECTDIR}/_ext/507866066/Telnet.o: ../../Microchip/TCPIP_Stack/Telnet.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/Telnet.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/Telnet.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/Telnet.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/Telnet.o.d" -o ${OBJECTDIR}/_ext/507866066/Telnet.o ../../Microchip/TCPIP_Stack/Telnet.c  
	
${OBJECTDIR}/_ext/507866066/TFTPc.o: ../../Microchip/TCPIP_Stack/TFTPc.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/TFTPc.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/TFTPc.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/TFTPc.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/TFTPc.o.d" -o ${OBJECTDIR}/_ext/507866066/TFTPc.o ../../Microchip/TCPIP_Stack/TFTPc.c  
	
${OBJECTDIR}/_ext/507866066/Tick.o: ../../Microchip/TCPIP_Stack/Tick.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/Tick.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/Tick.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/Tick.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/Tick.o.d" -o ${OBJECTDIR}/_ext/507866066/Tick.o ../../Microchip/TCPIP_Stack/Tick.c  
	
${OBJECTDIR}/_ext/507866066/UDP.o: ../../Microchip/TCPIP_Stack/UDP.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/UDP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/UDP.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/UDP.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MMD -MF "${OBJECTDIR}/_ext/507866066/UDP.o.d" -o ${OBJECTDIR}/_ext/507866066/UDP.o ../../Microchip/TCPIP_Stack/UDP.c  
	
${OBJECTDIR}/_ext/507866066/dnpv3.o: ../../Microchip/TCPIP_Stack/dnpv3.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/dnpv3.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/dnpv3.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/dnpv3.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/dnpv3.o.d" -o ${OBJECTDIR}/_ext/507866066/dnpv3.o ../../Microchip/TCPIP_Stack/dnpv3.c  
	
${OBJECTDIR}/_ext/1236907501/aes.o: ../../wolfssl-3.7.0/wolfcrypt/src/aes.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/aes.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/aes.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/aes.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/aes.o.d" -o ${OBJECTDIR}/_ext/1236907501/aes.o ../../wolfssl-3.7.0/wolfcrypt/src/aes.c  
	
${OBJECTDIR}/_ext/1236907501/arc4.o: ../../wolfssl-3.7.0/wolfcrypt/src/arc4.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/arc4.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/arc4.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/arc4.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/arc4.o.d" -o ${OBJECTDIR}/_ext/1236907501/arc4.o ../../wolfssl-3.7.0/wolfcrypt/src/arc4.c  
	
${OBJECTDIR}/_ext/1236907501/asm.o: ../../wolfssl-3.7.0/wolfcrypt/src/asm.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/asm.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/asm.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/asm.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/asm.o.d" -o ${OBJECTDIR}/_ext/1236907501/asm.o ../../wolfssl-3.7.0/wolfcrypt/src/asm.c  
	
${OBJECTDIR}/_ext/1236907501/asn.o: ../../wolfssl-3.7.0/wolfcrypt/src/asn.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/asn.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/asn.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/asn.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/asn.o.d" -o ${OBJECTDIR}/_ext/1236907501/asn.o ../../wolfssl-3.7.0/wolfcrypt/src/asn.c  
	
${OBJECTDIR}/_ext/1236907501/blake2b.o: ../../wolfssl-3.7.0/wolfcrypt/src/blake2b.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/blake2b.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/blake2b.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/blake2b.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/blake2b.o.d" -o ${OBJECTDIR}/_ext/1236907501/blake2b.o ../../wolfssl-3.7.0/wolfcrypt/src/blake2b.c  
	
${OBJECTDIR}/_ext/1236907501/camellia.o: ../../wolfssl-3.7.0/wolfcrypt/src/camellia.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/camellia.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/camellia.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/camellia.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/camellia.o.d" -o ${OBJECTDIR}/_ext/1236907501/camellia.o ../../wolfssl-3.7.0/wolfcrypt/src/camellia.c  
	
${OBJECTDIR}/_ext/1236907501/chacha.o: ../../wolfssl-3.7.0/wolfcrypt/src/chacha.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/chacha.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/chacha.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/chacha.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/chacha.o.d" -o ${OBJECTDIR}/_ext/1236907501/chacha.o ../../wolfssl-3.7.0/wolfcrypt/src/chacha.c  
	
${OBJECTDIR}/_ext/1236907501/chacha20_poly1305.o: ../../wolfssl-3.7.0/wolfcrypt/src/chacha20_poly1305.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/chacha20_poly1305.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/chacha20_poly1305.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/chacha20_poly1305.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/chacha20_poly1305.o.d" -o ${OBJECTDIR}/_ext/1236907501/chacha20_poly1305.o ../../wolfssl-3.7.0/wolfcrypt/src/chacha20_poly1305.c  
	
${OBJECTDIR}/_ext/1236907501/coding.o: ../../wolfssl-3.7.0/wolfcrypt/src/coding.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/coding.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/coding.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/coding.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/coding.o.d" -o ${OBJECTDIR}/_ext/1236907501/coding.o ../../wolfssl-3.7.0/wolfcrypt/src/coding.c  
	
${OBJECTDIR}/_ext/1236907501/compress.o: ../../wolfssl-3.7.0/wolfcrypt/src/compress.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/compress.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/compress.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/compress.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/compress.o.d" -o ${OBJECTDIR}/_ext/1236907501/compress.o ../../wolfssl-3.7.0/wolfcrypt/src/compress.c  
	
${OBJECTDIR}/_ext/1236907501/curve25519.o: ../../wolfssl-3.7.0/wolfcrypt/src/curve25519.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/curve25519.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/curve25519.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/curve25519.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/curve25519.o.d" -o ${OBJECTDIR}/_ext/1236907501/curve25519.o ../../wolfssl-3.7.0/wolfcrypt/src/curve25519.c  
	
${OBJECTDIR}/_ext/1236907501/des3.o: ../../wolfssl-3.7.0/wolfcrypt/src/des3.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/des3.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/des3.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/des3.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/des3.o.d" -o ${OBJECTDIR}/_ext/1236907501/des3.o ../../wolfssl-3.7.0/wolfcrypt/src/des3.c  
	
${OBJECTDIR}/_ext/1236907501/dh.o: ../../wolfssl-3.7.0/wolfcrypt/src/dh.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/dh.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/dh.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/dh.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/dh.o.d" -o ${OBJECTDIR}/_ext/1236907501/dh.o ../../wolfssl-3.7.0/wolfcrypt/src/dh.c  
	
${OBJECTDIR}/_ext/1236907501/dsa.o: ../../wolfssl-3.7.0/wolfcrypt/src/dsa.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/dsa.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/dsa.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/dsa.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/dsa.o.d" -o ${OBJECTDIR}/_ext/1236907501/dsa.o ../../wolfssl-3.7.0/wolfcrypt/src/dsa.c  
	
${OBJECTDIR}/_ext/1236907501/ecc.o: ../../wolfssl-3.7.0/wolfcrypt/src/ecc.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ecc.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ecc.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/ecc.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/ecc.o.d" -o ${OBJECTDIR}/_ext/1236907501/ecc.o ../../wolfssl-3.7.0/wolfcrypt/src/ecc.c  
	
${OBJECTDIR}/_ext/1236907501/ecc_fp.o: ../../wolfssl-3.7.0/wolfcrypt/src/ecc_fp.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ecc_fp.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ecc_fp.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/ecc_fp.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/ecc_fp.o.d" -o ${OBJECTDIR}/_ext/1236907501/ecc_fp.o ../../wolfssl-3.7.0/wolfcrypt/src/ecc_fp.c  
	
${OBJECTDIR}/_ext/1236907501/ed25519.o: ../../wolfssl-3.7.0/wolfcrypt/src/ed25519.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ed25519.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ed25519.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/ed25519.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/ed25519.o.d" -o ${OBJECTDIR}/_ext/1236907501/ed25519.o ../../wolfssl-3.7.0/wolfcrypt/src/ed25519.c  
	
${OBJECTDIR}/_ext/1236907501/error.o: ../../wolfssl-3.7.0/wolfcrypt/src/error.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/error.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/error.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/error.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/error.o.d" -o ${OBJECTDIR}/_ext/1236907501/error.o ../../wolfssl-3.7.0/wolfcrypt/src/error.c  
	
${OBJECTDIR}/_ext/1236907501/fe_low_mem.o: ../../wolfssl-3.7.0/wolfcrypt/src/fe_low_mem.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/fe_low_mem.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/fe_low_mem.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/fe_low_mem.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/fe_low_mem.o.d" -o ${OBJECTDIR}/_ext/1236907501/fe_low_mem.o ../../wolfssl-3.7.0/wolfcrypt/src/fe_low_mem.c  
	
${OBJECTDIR}/_ext/1236907501/fe_operations.o: ../../wolfssl-3.7.0/wolfcrypt/src/fe_operations.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/fe_operations.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/fe_operations.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/fe_operations.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/fe_operations.o.d" -o ${OBJECTDIR}/_ext/1236907501/fe_operations.o ../../wolfssl-3.7.0/wolfcrypt/src/fe_operations.c  
	
${OBJECTDIR}/_ext/1236907501/ge_low_mem.o: ../../wolfssl-3.7.0/wolfcrypt/src/ge_low_mem.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ge_low_mem.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ge_low_mem.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/ge_low_mem.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/ge_low_mem.o.d" -o ${OBJECTDIR}/_ext/1236907501/ge_low_mem.o ../../wolfssl-3.7.0/wolfcrypt/src/ge_low_mem.c  
	
${OBJECTDIR}/_ext/1236907501/ge_operations.o: ../../wolfssl-3.7.0/wolfcrypt/src/ge_operations.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ge_operations.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ge_operations.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/ge_operations.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/ge_operations.o.d" -o ${OBJECTDIR}/_ext/1236907501/ge_operations.o ../../wolfssl-3.7.0/wolfcrypt/src/ge_operations.c  
	
${OBJECTDIR}/_ext/1236907501/hash.o: ../../wolfssl-3.7.0/wolfcrypt/src/hash.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/hash.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/hash.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/hash.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/hash.o.d" -o ${OBJECTDIR}/_ext/1236907501/hash.o ../../wolfssl-3.7.0/wolfcrypt/src/hash.c  
	
${OBJECTDIR}/_ext/1236907501/hc128.o: ../../wolfssl-3.7.0/wolfcrypt/src/hc128.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/hc128.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/hc128.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/hc128.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/hc128.o.d" -o ${OBJECTDIR}/_ext/1236907501/hc128.o ../../wolfssl-3.7.0/wolfcrypt/src/hc128.c  
	
${OBJECTDIR}/_ext/1236907501/hmac.o: ../../wolfssl-3.7.0/wolfcrypt/src/hmac.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/hmac.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/hmac.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/hmac.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/hmac.o.d" -o ${OBJECTDIR}/_ext/1236907501/hmac.o ../../wolfssl-3.7.0/wolfcrypt/src/hmac.c  
	
${OBJECTDIR}/_ext/1236907501/idea.o: ../../wolfssl-3.7.0/wolfcrypt/src/idea.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/idea.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/idea.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/idea.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/idea.o.d" -o ${OBJECTDIR}/_ext/1236907501/idea.o ../../wolfssl-3.7.0/wolfcrypt/src/idea.c  
	
${OBJECTDIR}/_ext/1236907501/integer.o: ../../wolfssl-3.7.0/wolfcrypt/src/integer.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/integer.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/integer.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/integer.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/integer.o.d" -o ${OBJECTDIR}/_ext/1236907501/integer.o ../../wolfssl-3.7.0/wolfcrypt/src/integer.c  
	
${OBJECTDIR}/_ext/1236907501/logging.o: ../../wolfssl-3.7.0/wolfcrypt/src/logging.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/logging.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/logging.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/logging.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/logging.o.d" -o ${OBJECTDIR}/_ext/1236907501/logging.o ../../wolfssl-3.7.0/wolfcrypt/src/logging.c  
	
${OBJECTDIR}/_ext/1236907501/md2.o: ../../wolfssl-3.7.0/wolfcrypt/src/md2.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/md2.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/md2.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/md2.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/md2.o.d" -o ${OBJECTDIR}/_ext/1236907501/md2.o ../../wolfssl-3.7.0/wolfcrypt/src/md2.c  
	
${OBJECTDIR}/_ext/1236907501/md4.o: ../../wolfssl-3.7.0/wolfcrypt/src/md4.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/md4.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/md4.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/md4.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/md4.o.d" -o ${OBJECTDIR}/_ext/1236907501/md4.o ../../wolfssl-3.7.0/wolfcrypt/src/md4.c  
	
${OBJECTDIR}/_ext/1236907501/md5.o: ../../wolfssl-3.7.0/wolfcrypt/src/md5.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/md5.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/md5.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/md5.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/md5.o.d" -o ${OBJECTDIR}/_ext/1236907501/md5.o ../../wolfssl-3.7.0/wolfcrypt/src/md5.c  
	
${OBJECTDIR}/_ext/1236907501/memory.o: ../../wolfssl-3.7.0/wolfcrypt/src/memory.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/memory.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/memory.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/memory.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/memory.o.d" -o ${OBJECTDIR}/_ext/1236907501/memory.o ../../wolfssl-3.7.0/wolfcrypt/src/memory.c  
	
${OBJECTDIR}/_ext/1236907501/misc.o: ../../wolfssl-3.7.0/wolfcrypt/src/misc.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/misc.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/misc.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/misc.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/misc.o.d" -o ${OBJECTDIR}/_ext/1236907501/misc.o ../../wolfssl-3.7.0/wolfcrypt/src/misc.c  
	
${OBJECTDIR}/_ext/1236907501/pkcs7.o: ../../wolfssl-3.7.0/wolfcrypt/src/pkcs7.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/pkcs7.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/pkcs7.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/pkcs7.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/pkcs7.o.d" -o ${OBJECTDIR}/_ext/1236907501/pkcs7.o ../../wolfssl-3.7.0/wolfcrypt/src/pkcs7.c  
	
${OBJECTDIR}/_ext/1236907501/poly1305.o: ../../wolfssl-3.7.0/wolfcrypt/src/poly1305.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/poly1305.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/poly1305.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/poly1305.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/poly1305.o.d" -o ${OBJECTDIR}/_ext/1236907501/poly1305.o ../../wolfssl-3.7.0/wolfcrypt/src/poly1305.c  
	
${OBJECTDIR}/_ext/1236907501/pwdbased.o: ../../wolfssl-3.7.0/wolfcrypt/src/pwdbased.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/pwdbased.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/pwdbased.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/pwdbased.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/pwdbased.o.d" -o ${OBJECTDIR}/_ext/1236907501/pwdbased.o ../../wolfssl-3.7.0/wolfcrypt/src/pwdbased.c  
	
${OBJECTDIR}/_ext/1236907501/rabbit.o: ../../wolfssl-3.7.0/wolfcrypt/src/rabbit.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/rabbit.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/rabbit.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/rabbit.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/rabbit.o.d" -o ${OBJECTDIR}/_ext/1236907501/rabbit.o ../../wolfssl-3.7.0/wolfcrypt/src/rabbit.c  
	
${OBJECTDIR}/_ext/1236907501/ripemd.o: ../../wolfssl-3.7.0/wolfcrypt/src/ripemd.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ripemd.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ripemd.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/ripemd.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/ripemd.o.d" -o ${OBJECTDIR}/_ext/1236907501/ripemd.o ../../wolfssl-3.7.0/wolfcrypt/src/ripemd.c  
	
${OBJECTDIR}/_ext/1236907501/sha.o: ../../wolfssl-3.7.0/wolfcrypt/src/sha.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/sha.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/sha.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/sha.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/sha.o.d" -o ${OBJECTDIR}/_ext/1236907501/sha.o ../../wolfssl-3.7.0/wolfcrypt/src/sha.c  
	
${OBJECTDIR}/_ext/1236907501/sha256.o: ../../wolfssl-3.7.0/wolfcrypt/src/sha256.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/sha256.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/sha256.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/sha256.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/sha256.o.d" -o ${OBJECTDIR}/_ext/1236907501/sha256.o ../../wolfssl-3.7.0/wolfcrypt/src/sha256.c  
	
${OBJECTDIR}/_ext/1236907501/sha512.o: ../../wolfssl-3.7.0/wolfcrypt/src/sha512.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/sha512.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/sha512.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/sha512.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/sha512.o.d" -o ${OBJECTDIR}/_ext/1236907501/sha512.o ../../wolfssl-3.7.0/wolfcrypt/src/sha512.c  
	
${OBJECTDIR}/_ext/1236907501/srp.o: ../../wolfssl-3.7.0/wolfcrypt/src/srp.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/srp.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/srp.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/srp.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/srp.o.d" -o ${OBJECTDIR}/_ext/1236907501/srp.o ../../wolfssl-3.7.0/wolfcrypt/src/srp.c  
	
${OBJECTDIR}/_ext/1236907501/tfm.o: ../../wolfssl-3.7.0/wolfcrypt/src/tfm.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/tfm.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/tfm.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/tfm.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/tfm.o.d" -o ${OBJECTDIR}/_ext/1236907501/tfm.o ../../wolfssl-3.7.0/wolfcrypt/src/tfm.c  
	
${OBJECTDIR}/_ext/1236907501/w_random.o: ../../wolfssl-3.7.0/wolfcrypt/src/w_random.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/w_random.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/w_random.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/w_random.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/w_random.o.d" -o ${OBJECTDIR}/_ext/1236907501/w_random.o ../../wolfssl-3.7.0/wolfcrypt/src/w_random.c  
	
${OBJECTDIR}/_ext/1236907501/w_rsa.o: ../../wolfssl-3.7.0/wolfcrypt/src/w_rsa.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/w_rsa.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/w_rsa.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/w_rsa.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/w_rsa.o.d" -o ${OBJECTDIR}/_ext/1236907501/w_rsa.o ../../wolfssl-3.7.0/wolfcrypt/src/w_rsa.c  
	
${OBJECTDIR}/_ext/1236907501/wc_encrypt.o: ../../wolfssl-3.7.0/wolfcrypt/src/wc_encrypt.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/wc_encrypt.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/wc_encrypt.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/wc_encrypt.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/wc_encrypt.o.d" -o ${OBJECTDIR}/_ext/1236907501/wc_encrypt.o ../../wolfssl-3.7.0/wolfcrypt/src/wc_encrypt.c  
	
${OBJECTDIR}/_ext/1236907501/wc_port.o: ../../wolfssl-3.7.0/wolfcrypt/src/wc_port.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/wc_port.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/wc_port.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/wc_port.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/wc_port.o.d" -o ${OBJECTDIR}/_ext/1236907501/wc_port.o ../../wolfssl-3.7.0/wolfcrypt/src/wc_port.c  
	
${OBJECTDIR}/_ext/310630624/crl.o: ../../wolfssl-3.7.0/src/crl.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/310630624" 
	@${RM} ${OBJECTDIR}/_ext/310630624/crl.o.d 
	@${RM} ${OBJECTDIR}/_ext/310630624/crl.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/310630624/crl.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/310630624/crl.o.d" -o ${OBJECTDIR}/_ext/310630624/crl.o ../../wolfssl-3.7.0/src/crl.c  
	
${OBJECTDIR}/_ext/310630624/internal.o: ../../wolfssl-3.7.0/src/internal.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/310630624" 
	@${RM} ${OBJECTDIR}/_ext/310630624/internal.o.d 
	@${RM} ${OBJECTDIR}/_ext/310630624/internal.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/310630624/internal.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/310630624/internal.o.d" -o ${OBJECTDIR}/_ext/310630624/internal.o ../../wolfssl-3.7.0/src/internal.c  
	
${OBJECTDIR}/_ext/310630624/io.o: ../../wolfssl-3.7.0/src/io.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/310630624" 
	@${RM} ${OBJECTDIR}/_ext/310630624/io.o.d 
	@${RM} ${OBJECTDIR}/_ext/310630624/io.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/310630624/io.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/310630624/io.o.d" -o ${OBJECTDIR}/_ext/310630624/io.o ../../wolfssl-3.7.0/src/io.c  
	
${OBJECTDIR}/_ext/310630624/keys.o: ../../wolfssl-3.7.0/src/keys.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/310630624" 
	@${RM} ${OBJECTDIR}/_ext/310630624/keys.o.d 
	@${RM} ${OBJECTDIR}/_ext/310630624/keys.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/310630624/keys.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/310630624/keys.o.d" -o ${OBJECTDIR}/_ext/310630624/keys.o ../../wolfssl-3.7.0/src/keys.c  
	
${OBJECTDIR}/_ext/310630624/ocsp.o: ../../wolfssl-3.7.0/src/ocsp.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/310630624" 
	@${RM} ${OBJECTDIR}/_ext/310630624/ocsp.o.d 
	@${RM} ${OBJECTDIR}/_ext/310630624/ocsp.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/310630624/ocsp.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/310630624/ocsp.o.d" -o ${OBJECTDIR}/_ext/310630624/ocsp.o ../../wolfssl-3.7.0/src/ocsp.c  
	
${OBJECTDIR}/_ext/310630624/sniffer.o: ../../wolfssl-3.7.0/src/sniffer.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/310630624" 
	@${RM} ${OBJECTDIR}/_ext/310630624/sniffer.o.d 
	@${RM} ${OBJECTDIR}/_ext/310630624/sniffer.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/310630624/sniffer.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/310630624/sniffer.o.d" -o ${OBJECTDIR}/_ext/310630624/sniffer.o ../../wolfssl-3.7.0/src/sniffer.c  
	
${OBJECTDIR}/_ext/310630624/tls.o: ../../wolfssl-3.7.0/src/tls.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/310630624" 
	@${RM} ${OBJECTDIR}/_ext/310630624/tls.o.d 
	@${RM} ${OBJECTDIR}/_ext/310630624/tls.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/310630624/tls.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/310630624/tls.o.d" -o ${OBJECTDIR}/_ext/310630624/tls.o ../../wolfssl-3.7.0/src/tls.c  
	
${OBJECTDIR}/_ext/310630624/w_ssl.o: ../../wolfssl-3.7.0/src/w_ssl.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/310630624" 
	@${RM} ${OBJECTDIR}/_ext/310630624/w_ssl.o.d 
	@${RM} ${OBJECTDIR}/_ext/310630624/w_ssl.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/310630624/w_ssl.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/310630624/w_ssl.o.d" -o ${OBJECTDIR}/_ext/310630624/w_ssl.o ../../wolfssl-3.7.0/src/w_ssl.c  
	
${OBJECTDIR}/_ext/1472/CustomHTTPApp.o: ../CustomHTTPApp.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1472" 
	@${RM} ${OBJECTDIR}/_ext/1472/CustomHTTPApp.o.d 
	@${RM} ${OBJECTDIR}/_ext/1472/CustomHTTPApp.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1472/CustomHTTPApp.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O2 -MMD -MF "${OBJECTDIR}/_ext/1472/CustomHTTPApp.o.d" -o ${OBJECTDIR}/_ext/1472/CustomHTTPApp.o ../CustomHTTPApp.c  
	
${OBJECTDIR}/_ext/1472/CustomSNMPApp.o: ../CustomSNMPApp.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1472" 
	@${RM} ${OBJECTDIR}/_ext/1472/CustomSNMPApp.o.d 
	@${RM} ${OBJECTDIR}/_ext/1472/CustomSNMPApp.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1472/CustomSNMPApp.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O2 -MMD -MF "${OBJECTDIR}/_ext/1472/CustomSNMPApp.o.d" -o ${OBJECTDIR}/_ext/1472/CustomSNMPApp.o ../CustomSNMPApp.c  
	
${OBJECTDIR}/_ext/1472/Main.o: ../Main.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1472" 
	@${RM} ${OBJECTDIR}/_ext/1472/Main.o.d 
	@${RM} ${OBJECTDIR}/_ext/1472/Main.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1472/Main.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MMD -MF "${OBJECTDIR}/_ext/1472/Main.o.d" -o ${OBJECTDIR}/_ext/1472/Main.o ../Main.c  
	
${OBJECTDIR}/_ext/1472/SMTPApp.o: ../SMTPApp.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1472" 
	@${RM} ${OBJECTDIR}/_ext/1472/SMTPApp.o.d 
	@${RM} ${OBJECTDIR}/_ext/1472/SMTPApp.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1472/SMTPApp.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1472/SMTPApp.o.d" -o ${OBJECTDIR}/_ext/1472/SMTPApp.o ../SMTPApp.c  
	
${OBJECTDIR}/_ext/1472/CustomSSLCert.o: ../CustomSSLCert.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1472" 
	@${RM} ${OBJECTDIR}/_ext/1472/CustomSSLCert.o.d 
	@${RM} ${OBJECTDIR}/_ext/1472/CustomSSLCert.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1472/CustomSSLCert.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1472/CustomSSLCert.o.d" -o ${OBJECTDIR}/_ext/1472/CustomSSLCert.o ../CustomSSLCert.c  
	
${OBJECTDIR}/_ext/1472/GenericTCPServer.o: ../GenericTCPServer.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1472" 
	@${RM} ${OBJECTDIR}/_ext/1472/GenericTCPServer.o.d 
	@${RM} ${OBJECTDIR}/_ext/1472/GenericTCPServer.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1472/GenericTCPServer.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O2 -MMD -MF "${OBJECTDIR}/_ext/1472/GenericTCPServer.o.d" -o ${OBJECTDIR}/_ext/1472/GenericTCPServer.o ../GenericTCPServer.c  
	
${OBJECTDIR}/_ext/1472/UDPMulticastServer.o: ../UDPMulticastServer.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1472" 
	@${RM} ${OBJECTDIR}/_ext/1472/UDPMulticastServer.o.d 
	@${RM} ${OBJECTDIR}/_ext/1472/UDPMulticastServer.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1472/UDPMulticastServer.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O2 -MMD -MF "${OBJECTDIR}/_ext/1472/UDPMulticastServer.o.d" -o ${OBJECTDIR}/_ext/1472/UDPMulticastServer.o ../UDPMulticastServer.c  
	
else
${OBJECTDIR}/_ext/507866066/Announce.o: ../../Microchip/TCPIP_Stack/Announce.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/Announce.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/Announce.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/Announce.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/Announce.o.d" -o ${OBJECTDIR}/_ext/507866066/Announce.o ../../Microchip/TCPIP_Stack/Announce.c  
	
${OBJECTDIR}/_ext/507866066/ARCFOUR.o: ../../Microchip/TCPIP_Stack/ARCFOUR.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/ARCFOUR.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/ARCFOUR.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/ARCFOUR.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/ARCFOUR.o.d" -o ${OBJECTDIR}/_ext/507866066/ARCFOUR.o ../../Microchip/TCPIP_Stack/ARCFOUR.c  
	
${OBJECTDIR}/_ext/507866066/ARP.o: ../../Microchip/TCPIP_Stack/ARP.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/ARP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/ARP.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/ARP.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/ARP.o.d" -o ${OBJECTDIR}/_ext/507866066/ARP.o ../../Microchip/TCPIP_Stack/ARP.c  
	
${OBJECTDIR}/_ext/507866066/AutoIP.o: ../../Microchip/TCPIP_Stack/AutoIP.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/AutoIP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/AutoIP.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/AutoIP.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/AutoIP.o.d" -o ${OBJECTDIR}/_ext/507866066/AutoIP.o ../../Microchip/TCPIP_Stack/AutoIP.c  
	
${OBJECTDIR}/_ext/507866066/BerkeleyAPI.o: ../../Microchip/TCPIP_Stack/BerkeleyAPI.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/BerkeleyAPI.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/BerkeleyAPI.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/BerkeleyAPI.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/BerkeleyAPI.o.d" -o ${OBJECTDIR}/_ext/507866066/BerkeleyAPI.o ../../Microchip/TCPIP_Stack/BerkeleyAPI.c  
	
${OBJECTDIR}/_ext/507866066/BigInt.o: ../../Microchip/TCPIP_Stack/BigInt.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/BigInt.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/BigInt.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/BigInt.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/BigInt.o.d" -o ${OBJECTDIR}/_ext/507866066/BigInt.o ../../Microchip/TCPIP_Stack/BigInt.c  
	
${OBJECTDIR}/_ext/507866066/Delay.o: ../../Microchip/TCPIP_Stack/Delay.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/Delay.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/Delay.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/Delay.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/Delay.o.d" -o ${OBJECTDIR}/_ext/507866066/Delay.o ../../Microchip/TCPIP_Stack/Delay.c  
	
${OBJECTDIR}/_ext/507866066/DHCP.o: ../../Microchip/TCPIP_Stack/DHCP.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/DHCP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/DHCP.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/DHCP.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/DHCP.o.d" -o ${OBJECTDIR}/_ext/507866066/DHCP.o ../../Microchip/TCPIP_Stack/DHCP.c  
	
${OBJECTDIR}/_ext/507866066/DHCPs.o: ../../Microchip/TCPIP_Stack/DHCPs.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/DHCPs.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/DHCPs.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/DHCPs.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/DHCPs.o.d" -o ${OBJECTDIR}/_ext/507866066/DHCPs.o ../../Microchip/TCPIP_Stack/DHCPs.c  
	
${OBJECTDIR}/_ext/507866066/DNS.o: ../../Microchip/TCPIP_Stack/DNS.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/DNS.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/DNS.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/DNS.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MMD -MF "${OBJECTDIR}/_ext/507866066/DNS.o.d" -o ${OBJECTDIR}/_ext/507866066/DNS.o ../../Microchip/TCPIP_Stack/DNS.c  
	
${OBJECTDIR}/_ext/507866066/DNSs.o: ../../Microchip/TCPIP_Stack/DNSs.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/DNSs.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/DNSs.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/DNSs.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/DNSs.o.d" -o ${OBJECTDIR}/_ext/507866066/DNSs.o ../../Microchip/TCPIP_Stack/DNSs.c  
	
${OBJECTDIR}/_ext/507866066/DynDNS.o: ../../Microchip/TCPIP_Stack/DynDNS.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/DynDNS.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/DynDNS.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/DynDNS.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/DynDNS.o.d" -o ${OBJECTDIR}/_ext/507866066/DynDNS.o ../../Microchip/TCPIP_Stack/DynDNS.c  
	
${OBJECTDIR}/_ext/507866066/ENC28J60.o: ../../Microchip/TCPIP_Stack/ENC28J60.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/ENC28J60.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/ENC28J60.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/ENC28J60.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/ENC28J60.o.d" -o ${OBJECTDIR}/_ext/507866066/ENC28J60.o ../../Microchip/TCPIP_Stack/ENC28J60.c  
	
${OBJECTDIR}/_ext/507866066/ENCX24J600.o: ../../Microchip/TCPIP_Stack/ENCX24J600.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/ENCX24J600.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/ENCX24J600.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/ENCX24J600.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/ENCX24J600.o.d" -o ${OBJECTDIR}/_ext/507866066/ENCX24J600.o ../../Microchip/TCPIP_Stack/ENCX24J600.c  
	
${OBJECTDIR}/_ext/507866066/FileSystem.o: ../../Microchip/TCPIP_Stack/FileSystem.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/FileSystem.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/FileSystem.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/FileSystem.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/FileSystem.o.d" -o ${OBJECTDIR}/_ext/507866066/FileSystem.o ../../Microchip/TCPIP_Stack/FileSystem.c  
	
${OBJECTDIR}/_ext/507866066/FTP.o: ../../Microchip/TCPIP_Stack/FTP.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/FTP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/FTP.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/FTP.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/FTP.o.d" -o ${OBJECTDIR}/_ext/507866066/FTP.o ../../Microchip/TCPIP_Stack/FTP.c  
	
${OBJECTDIR}/_ext/507866066/Hashes.o: ../../Microchip/TCPIP_Stack/Hashes.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/Hashes.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/Hashes.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/Hashes.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/Hashes.o.d" -o ${OBJECTDIR}/_ext/507866066/Hashes.o ../../Microchip/TCPIP_Stack/Hashes.c  
	
${OBJECTDIR}/_ext/507866066/Helpers.o: ../../Microchip/TCPIP_Stack/Helpers.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/Helpers.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/Helpers.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/Helpers.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/Helpers.o.d" -o ${OBJECTDIR}/_ext/507866066/Helpers.o ../../Microchip/TCPIP_Stack/Helpers.c  
	
${OBJECTDIR}/_ext/507866066/HTTP2.o: ../../Microchip/TCPIP_Stack/HTTP2.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/HTTP2.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/HTTP2.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/HTTP2.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/HTTP2.o.d" -o ${OBJECTDIR}/_ext/507866066/HTTP2.o ../../Microchip/TCPIP_Stack/HTTP2.c  
	
${OBJECTDIR}/_ext/507866066/ICMP.o: ../../Microchip/TCPIP_Stack/ICMP.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/ICMP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/ICMP.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/ICMP.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/ICMP.o.d" -o ${OBJECTDIR}/_ext/507866066/ICMP.o ../../Microchip/TCPIP_Stack/ICMP.c  
	
${OBJECTDIR}/_ext/507866066/IGMPV2.o: ../../Microchip/TCPIP_Stack/IGMPV2.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/IGMPV2.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/IGMPV2.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/IGMPV2.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/IGMPV2.o.d" -o ${OBJECTDIR}/_ext/507866066/IGMPV2.o ../../Microchip/TCPIP_Stack/IGMPV2.c  
	
${OBJECTDIR}/_ext/507866066/IP.o: ../../Microchip/TCPIP_Stack/IP.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/IP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/IP.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/IP.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/IP.o.d" -o ${OBJECTDIR}/_ext/507866066/IP.o ../../Microchip/TCPIP_Stack/IP.c  
	
${OBJECTDIR}/_ext/507866066/MODBUSTCPServer.o: ../../Microchip/TCPIP_Stack/MODBUSTCPServer.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/MODBUSTCPServer.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/MODBUSTCPServer.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/MODBUSTCPServer.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MMD -MF "${OBJECTDIR}/_ext/507866066/MODBUSTCPServer.o.d" -o ${OBJECTDIR}/_ext/507866066/MODBUSTCPServer.o ../../Microchip/TCPIP_Stack/MODBUSTCPServer.c  
	
${OBJECTDIR}/_ext/507866066/MPFS2.o: ../../Microchip/TCPIP_Stack/MPFS2.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/MPFS2.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/MPFS2.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/MPFS2.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/MPFS2.o.d" -o ${OBJECTDIR}/_ext/507866066/MPFS2.o ../../Microchip/TCPIP_Stack/MPFS2.c  
	
${OBJECTDIR}/_ext/507866066/NBNS.o: ../../Microchip/TCPIP_Stack/NBNS.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/NBNS.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/NBNS.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/NBNS.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/NBNS.o.d" -o ${OBJECTDIR}/_ext/507866066/NBNS.o ../../Microchip/TCPIP_Stack/NBNS.c  
	
${OBJECTDIR}/_ext/507866066/Random.o: ../../Microchip/TCPIP_Stack/Random.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/Random.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/Random.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/Random.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/Random.o.d" -o ${OBJECTDIR}/_ext/507866066/Random.o ../../Microchip/TCPIP_Stack/Random.c  
	
${OBJECTDIR}/_ext/507866066/Reboot.o: ../../Microchip/TCPIP_Stack/Reboot.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/Reboot.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/Reboot.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/Reboot.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/Reboot.o.d" -o ${OBJECTDIR}/_ext/507866066/Reboot.o ../../Microchip/TCPIP_Stack/Reboot.c  
	
${OBJECTDIR}/_ext/507866066/RSA.o: ../../Microchip/TCPIP_Stack/RSA.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/RSA.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/RSA.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/RSA.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/RSA.o.d" -o ${OBJECTDIR}/_ext/507866066/RSA.o ../../Microchip/TCPIP_Stack/RSA.c  
	
${OBJECTDIR}/_ext/507866066/SMTP.o: ../../Microchip/TCPIP_Stack/SMTP.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/SMTP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/SMTP.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/SMTP.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/SMTP.o.d" -o ${OBJECTDIR}/_ext/507866066/SMTP.o ../../Microchip/TCPIP_Stack/SMTP.c  
	
${OBJECTDIR}/_ext/507866066/SNMP.o: ../../Microchip/TCPIP_Stack/SNMP.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/SNMP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/SNMP.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/SNMP.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/SNMP.o.d" -o ${OBJECTDIR}/_ext/507866066/SNMP.o ../../Microchip/TCPIP_Stack/SNMP.c  
	
${OBJECTDIR}/_ext/507866066/SNMPv3.o: ../../Microchip/TCPIP_Stack/SNMPv3.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/SNMPv3.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/SNMPv3.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/SNMPv3.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/SNMPv3.o.d" -o ${OBJECTDIR}/_ext/507866066/SNMPv3.o ../../Microchip/TCPIP_Stack/SNMPv3.c  
	
${OBJECTDIR}/_ext/507866066/SNMPv3USM.o: ../../Microchip/TCPIP_Stack/SNMPv3USM.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/SNMPv3USM.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/SNMPv3USM.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/SNMPv3USM.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/SNMPv3USM.o.d" -o ${OBJECTDIR}/_ext/507866066/SNMPv3USM.o ../../Microchip/TCPIP_Stack/SNMPv3USM.c  
	
${OBJECTDIR}/_ext/507866066/SNTP.o: ../../Microchip/TCPIP_Stack/SNTP.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/SNTP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/SNTP.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/SNTP.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/SNTP.o.d" -o ${OBJECTDIR}/_ext/507866066/SNTP.o ../../Microchip/TCPIP_Stack/SNTP.c  
	
${OBJECTDIR}/_ext/507866066/SPIEEPROM.o: ../../Microchip/TCPIP_Stack/SPIEEPROM.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/SPIEEPROM.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/SPIEEPROM.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/SPIEEPROM.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/SPIEEPROM.o.d" -o ${OBJECTDIR}/_ext/507866066/SPIEEPROM.o ../../Microchip/TCPIP_Stack/SPIEEPROM.c  
	
${OBJECTDIR}/_ext/507866066/SSL.o: ../../Microchip/TCPIP_Stack/SSL.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/SSL.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/SSL.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/SSL.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/SSL.o.d" -o ${OBJECTDIR}/_ext/507866066/SSL.o ../../Microchip/TCPIP_Stack/SSL.c  
	
${OBJECTDIR}/_ext/507866066/StackTsk.o: ../../Microchip/TCPIP_Stack/StackTsk.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/StackTsk.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/StackTsk.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/StackTsk.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/StackTsk.o.d" -o ${OBJECTDIR}/_ext/507866066/StackTsk.o ../../Microchip/TCPIP_Stack/StackTsk.c  
	
${OBJECTDIR}/_ext/507866066/TCP.o: ../../Microchip/TCPIP_Stack/TCP.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/TCP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/TCP.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/TCP.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/TCP.o.d" -o ${OBJECTDIR}/_ext/507866066/TCP.o ../../Microchip/TCPIP_Stack/TCP.c  
	
${OBJECTDIR}/_ext/507866066/Telnet.o: ../../Microchip/TCPIP_Stack/Telnet.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/Telnet.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/Telnet.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/Telnet.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/Telnet.o.d" -o ${OBJECTDIR}/_ext/507866066/Telnet.o ../../Microchip/TCPIP_Stack/Telnet.c  
	
${OBJECTDIR}/_ext/507866066/TFTPc.o: ../../Microchip/TCPIP_Stack/TFTPc.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/TFTPc.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/TFTPc.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/TFTPc.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/TFTPc.o.d" -o ${OBJECTDIR}/_ext/507866066/TFTPc.o ../../Microchip/TCPIP_Stack/TFTPc.c  
	
${OBJECTDIR}/_ext/507866066/Tick.o: ../../Microchip/TCPIP_Stack/Tick.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/Tick.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/Tick.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/Tick.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/Tick.o.d" -o ${OBJECTDIR}/_ext/507866066/Tick.o ../../Microchip/TCPIP_Stack/Tick.c  
	
${OBJECTDIR}/_ext/507866066/UDP.o: ../../Microchip/TCPIP_Stack/UDP.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/UDP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/UDP.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/UDP.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MMD -MF "${OBJECTDIR}/_ext/507866066/UDP.o.d" -o ${OBJECTDIR}/_ext/507866066/UDP.o ../../Microchip/TCPIP_Stack/UDP.c  
	
${OBJECTDIR}/_ext/507866066/dnpv3.o: ../../Microchip/TCPIP_Stack/dnpv3.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/dnpv3.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/dnpv3.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/dnpv3.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/507866066/dnpv3.o.d" -o ${OBJECTDIR}/_ext/507866066/dnpv3.o ../../Microchip/TCPIP_Stack/dnpv3.c  
	
${OBJECTDIR}/_ext/1236907501/aes.o: ../../wolfssl-3.7.0/wolfcrypt/src/aes.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/aes.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/aes.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/aes.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/aes.o.d" -o ${OBJECTDIR}/_ext/1236907501/aes.o ../../wolfssl-3.7.0/wolfcrypt/src/aes.c  
	
${OBJECTDIR}/_ext/1236907501/arc4.o: ../../wolfssl-3.7.0/wolfcrypt/src/arc4.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/arc4.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/arc4.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/arc4.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/arc4.o.d" -o ${OBJECTDIR}/_ext/1236907501/arc4.o ../../wolfssl-3.7.0/wolfcrypt/src/arc4.c  
	
${OBJECTDIR}/_ext/1236907501/asm.o: ../../wolfssl-3.7.0/wolfcrypt/src/asm.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/asm.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/asm.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/asm.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/asm.o.d" -o ${OBJECTDIR}/_ext/1236907501/asm.o ../../wolfssl-3.7.0/wolfcrypt/src/asm.c  
	
${OBJECTDIR}/_ext/1236907501/asn.o: ../../wolfssl-3.7.0/wolfcrypt/src/asn.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/asn.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/asn.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/asn.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/asn.o.d" -o ${OBJECTDIR}/_ext/1236907501/asn.o ../../wolfssl-3.7.0/wolfcrypt/src/asn.c  
	
${OBJECTDIR}/_ext/1236907501/blake2b.o: ../../wolfssl-3.7.0/wolfcrypt/src/blake2b.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/blake2b.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/blake2b.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/blake2b.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/blake2b.o.d" -o ${OBJECTDIR}/_ext/1236907501/blake2b.o ../../wolfssl-3.7.0/wolfcrypt/src/blake2b.c  
	
${OBJECTDIR}/_ext/1236907501/camellia.o: ../../wolfssl-3.7.0/wolfcrypt/src/camellia.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/camellia.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/camellia.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/camellia.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/camellia.o.d" -o ${OBJECTDIR}/_ext/1236907501/camellia.o ../../wolfssl-3.7.0/wolfcrypt/src/camellia.c  
	
${OBJECTDIR}/_ext/1236907501/chacha.o: ../../wolfssl-3.7.0/wolfcrypt/src/chacha.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/chacha.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/chacha.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/chacha.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/chacha.o.d" -o ${OBJECTDIR}/_ext/1236907501/chacha.o ../../wolfssl-3.7.0/wolfcrypt/src/chacha.c  
	
${OBJECTDIR}/_ext/1236907501/chacha20_poly1305.o: ../../wolfssl-3.7.0/wolfcrypt/src/chacha20_poly1305.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/chacha20_poly1305.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/chacha20_poly1305.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/chacha20_poly1305.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/chacha20_poly1305.o.d" -o ${OBJECTDIR}/_ext/1236907501/chacha20_poly1305.o ../../wolfssl-3.7.0/wolfcrypt/src/chacha20_poly1305.c  
	
${OBJECTDIR}/_ext/1236907501/coding.o: ../../wolfssl-3.7.0/wolfcrypt/src/coding.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/coding.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/coding.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/coding.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/coding.o.d" -o ${OBJECTDIR}/_ext/1236907501/coding.o ../../wolfssl-3.7.0/wolfcrypt/src/coding.c  
	
${OBJECTDIR}/_ext/1236907501/compress.o: ../../wolfssl-3.7.0/wolfcrypt/src/compress.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/compress.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/compress.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/compress.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/compress.o.d" -o ${OBJECTDIR}/_ext/1236907501/compress.o ../../wolfssl-3.7.0/wolfcrypt/src/compress.c  
	
${OBJECTDIR}/_ext/1236907501/curve25519.o: ../../wolfssl-3.7.0/wolfcrypt/src/curve25519.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/curve25519.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/curve25519.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/curve25519.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/curve25519.o.d" -o ${OBJECTDIR}/_ext/1236907501/curve25519.o ../../wolfssl-3.7.0/wolfcrypt/src/curve25519.c  
	
${OBJECTDIR}/_ext/1236907501/des3.o: ../../wolfssl-3.7.0/wolfcrypt/src/des3.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/des3.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/des3.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/des3.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/des3.o.d" -o ${OBJECTDIR}/_ext/1236907501/des3.o ../../wolfssl-3.7.0/wolfcrypt/src/des3.c  
	
${OBJECTDIR}/_ext/1236907501/dh.o: ../../wolfssl-3.7.0/wolfcrypt/src/dh.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/dh.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/dh.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/dh.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/dh.o.d" -o ${OBJECTDIR}/_ext/1236907501/dh.o ../../wolfssl-3.7.0/wolfcrypt/src/dh.c  
	
${OBJECTDIR}/_ext/1236907501/dsa.o: ../../wolfssl-3.7.0/wolfcrypt/src/dsa.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/dsa.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/dsa.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/dsa.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/dsa.o.d" -o ${OBJECTDIR}/_ext/1236907501/dsa.o ../../wolfssl-3.7.0/wolfcrypt/src/dsa.c  
	
${OBJECTDIR}/_ext/1236907501/ecc.o: ../../wolfssl-3.7.0/wolfcrypt/src/ecc.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ecc.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ecc.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/ecc.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/ecc.o.d" -o ${OBJECTDIR}/_ext/1236907501/ecc.o ../../wolfssl-3.7.0/wolfcrypt/src/ecc.c  
	
${OBJECTDIR}/_ext/1236907501/ecc_fp.o: ../../wolfssl-3.7.0/wolfcrypt/src/ecc_fp.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ecc_fp.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ecc_fp.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/ecc_fp.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/ecc_fp.o.d" -o ${OBJECTDIR}/_ext/1236907501/ecc_fp.o ../../wolfssl-3.7.0/wolfcrypt/src/ecc_fp.c  
	
${OBJECTDIR}/_ext/1236907501/ed25519.o: ../../wolfssl-3.7.0/wolfcrypt/src/ed25519.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ed25519.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ed25519.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/ed25519.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/ed25519.o.d" -o ${OBJECTDIR}/_ext/1236907501/ed25519.o ../../wolfssl-3.7.0/wolfcrypt/src/ed25519.c  
	
${OBJECTDIR}/_ext/1236907501/error.o: ../../wolfssl-3.7.0/wolfcrypt/src/error.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/error.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/error.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/error.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/error.o.d" -o ${OBJECTDIR}/_ext/1236907501/error.o ../../wolfssl-3.7.0/wolfcrypt/src/error.c  
	
${OBJECTDIR}/_ext/1236907501/fe_low_mem.o: ../../wolfssl-3.7.0/wolfcrypt/src/fe_low_mem.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/fe_low_mem.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/fe_low_mem.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/fe_low_mem.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/fe_low_mem.o.d" -o ${OBJECTDIR}/_ext/1236907501/fe_low_mem.o ../../wolfssl-3.7.0/wolfcrypt/src/fe_low_mem.c  
	
${OBJECTDIR}/_ext/1236907501/fe_operations.o: ../../wolfssl-3.7.0/wolfcrypt/src/fe_operations.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/fe_operations.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/fe_operations.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/fe_operations.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/fe_operations.o.d" -o ${OBJECTDIR}/_ext/1236907501/fe_operations.o ../../wolfssl-3.7.0/wolfcrypt/src/fe_operations.c  
	
${OBJECTDIR}/_ext/1236907501/ge_low_mem.o: ../../wolfssl-3.7.0/wolfcrypt/src/ge_low_mem.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ge_low_mem.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ge_low_mem.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/ge_low_mem.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/ge_low_mem.o.d" -o ${OBJECTDIR}/_ext/1236907501/ge_low_mem.o ../../wolfssl-3.7.0/wolfcrypt/src/ge_low_mem.c  
	
${OBJECTDIR}/_ext/1236907501/ge_operations.o: ../../wolfssl-3.7.0/wolfcrypt/src/ge_operations.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ge_operations.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ge_operations.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/ge_operations.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/ge_operations.o.d" -o ${OBJECTDIR}/_ext/1236907501/ge_operations.o ../../wolfssl-3.7.0/wolfcrypt/src/ge_operations.c  
	
${OBJECTDIR}/_ext/1236907501/hash.o: ../../wolfssl-3.7.0/wolfcrypt/src/hash.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/hash.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/hash.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/hash.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/hash.o.d" -o ${OBJECTDIR}/_ext/1236907501/hash.o ../../wolfssl-3.7.0/wolfcrypt/src/hash.c  
	
${OBJECTDIR}/_ext/1236907501/hc128.o: ../../wolfssl-3.7.0/wolfcrypt/src/hc128.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/hc128.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/hc128.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/hc128.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/hc128.o.d" -o ${OBJECTDIR}/_ext/1236907501/hc128.o ../../wolfssl-3.7.0/wolfcrypt/src/hc128.c  
	
${OBJECTDIR}/_ext/1236907501/hmac.o: ../../wolfssl-3.7.0/wolfcrypt/src/hmac.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/hmac.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/hmac.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/hmac.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/hmac.o.d" -o ${OBJECTDIR}/_ext/1236907501/hmac.o ../../wolfssl-3.7.0/wolfcrypt/src/hmac.c  
	
${OBJECTDIR}/_ext/1236907501/idea.o: ../../wolfssl-3.7.0/wolfcrypt/src/idea.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/idea.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/idea.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/idea.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/idea.o.d" -o ${OBJECTDIR}/_ext/1236907501/idea.o ../../wolfssl-3.7.0/wolfcrypt/src/idea.c  
	
${OBJECTDIR}/_ext/1236907501/integer.o: ../../wolfssl-3.7.0/wolfcrypt/src/integer.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/integer.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/integer.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/integer.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/integer.o.d" -o ${OBJECTDIR}/_ext/1236907501/integer.o ../../wolfssl-3.7.0/wolfcrypt/src/integer.c  
	
${OBJECTDIR}/_ext/1236907501/logging.o: ../../wolfssl-3.7.0/wolfcrypt/src/logging.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/logging.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/logging.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/logging.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/logging.o.d" -o ${OBJECTDIR}/_ext/1236907501/logging.o ../../wolfssl-3.7.0/wolfcrypt/src/logging.c  
	
${OBJECTDIR}/_ext/1236907501/md2.o: ../../wolfssl-3.7.0/wolfcrypt/src/md2.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/md2.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/md2.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/md2.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/md2.o.d" -o ${OBJECTDIR}/_ext/1236907501/md2.o ../../wolfssl-3.7.0/wolfcrypt/src/md2.c  
	
${OBJECTDIR}/_ext/1236907501/md4.o: ../../wolfssl-3.7.0/wolfcrypt/src/md4.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/md4.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/md4.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/md4.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/md4.o.d" -o ${OBJECTDIR}/_ext/1236907501/md4.o ../../wolfssl-3.7.0/wolfcrypt/src/md4.c  
	
${OBJECTDIR}/_ext/1236907501/md5.o: ../../wolfssl-3.7.0/wolfcrypt/src/md5.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/md5.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/md5.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/md5.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/md5.o.d" -o ${OBJECTDIR}/_ext/1236907501/md5.o ../../wolfssl-3.7.0/wolfcrypt/src/md5.c  
	
${OBJECTDIR}/_ext/1236907501/memory.o: ../../wolfssl-3.7.0/wolfcrypt/src/memory.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/memory.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/memory.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/memory.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/memory.o.d" -o ${OBJECTDIR}/_ext/1236907501/memory.o ../../wolfssl-3.7.0/wolfcrypt/src/memory.c  
	
${OBJECTDIR}/_ext/1236907501/misc.o: ../../wolfssl-3.7.0/wolfcrypt/src/misc.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/misc.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/misc.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/misc.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/misc.o.d" -o ${OBJECTDIR}/_ext/1236907501/misc.o ../../wolfssl-3.7.0/wolfcrypt/src/misc.c  
	
${OBJECTDIR}/_ext/1236907501/pkcs7.o: ../../wolfssl-3.7.0/wolfcrypt/src/pkcs7.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/pkcs7.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/pkcs7.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/pkcs7.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/pkcs7.o.d" -o ${OBJECTDIR}/_ext/1236907501/pkcs7.o ../../wolfssl-3.7.0/wolfcrypt/src/pkcs7.c  
	
${OBJECTDIR}/_ext/1236907501/poly1305.o: ../../wolfssl-3.7.0/wolfcrypt/src/poly1305.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/poly1305.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/poly1305.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/poly1305.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/poly1305.o.d" -o ${OBJECTDIR}/_ext/1236907501/poly1305.o ../../wolfssl-3.7.0/wolfcrypt/src/poly1305.c  
	
${OBJECTDIR}/_ext/1236907501/pwdbased.o: ../../wolfssl-3.7.0/wolfcrypt/src/pwdbased.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/pwdbased.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/pwdbased.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/pwdbased.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/pwdbased.o.d" -o ${OBJECTDIR}/_ext/1236907501/pwdbased.o ../../wolfssl-3.7.0/wolfcrypt/src/pwdbased.c  
	
${OBJECTDIR}/_ext/1236907501/rabbit.o: ../../wolfssl-3.7.0/wolfcrypt/src/rabbit.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/rabbit.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/rabbit.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/rabbit.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/rabbit.o.d" -o ${OBJECTDIR}/_ext/1236907501/rabbit.o ../../wolfssl-3.7.0/wolfcrypt/src/rabbit.c  
	
${OBJECTDIR}/_ext/1236907501/ripemd.o: ../../wolfssl-3.7.0/wolfcrypt/src/ripemd.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ripemd.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ripemd.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/ripemd.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/ripemd.o.d" -o ${OBJECTDIR}/_ext/1236907501/ripemd.o ../../wolfssl-3.7.0/wolfcrypt/src/ripemd.c  
	
${OBJECTDIR}/_ext/1236907501/sha.o: ../../wolfssl-3.7.0/wolfcrypt/src/sha.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/sha.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/sha.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/sha.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/sha.o.d" -o ${OBJECTDIR}/_ext/1236907501/sha.o ../../wolfssl-3.7.0/wolfcrypt/src/sha.c  
	
${OBJECTDIR}/_ext/1236907501/sha256.o: ../../wolfssl-3.7.0/wolfcrypt/src/sha256.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/sha256.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/sha256.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/sha256.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/sha256.o.d" -o ${OBJECTDIR}/_ext/1236907501/sha256.o ../../wolfssl-3.7.0/wolfcrypt/src/sha256.c  
	
${OBJECTDIR}/_ext/1236907501/sha512.o: ../../wolfssl-3.7.0/wolfcrypt/src/sha512.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/sha512.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/sha512.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/sha512.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/sha512.o.d" -o ${OBJECTDIR}/_ext/1236907501/sha512.o ../../wolfssl-3.7.0/wolfcrypt/src/sha512.c  
	
${OBJECTDIR}/_ext/1236907501/srp.o: ../../wolfssl-3.7.0/wolfcrypt/src/srp.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/srp.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/srp.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/srp.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/srp.o.d" -o ${OBJECTDIR}/_ext/1236907501/srp.o ../../wolfssl-3.7.0/wolfcrypt/src/srp.c  
	
${OBJECTDIR}/_ext/1236907501/tfm.o: ../../wolfssl-3.7.0/wolfcrypt/src/tfm.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/tfm.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/tfm.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/tfm.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/tfm.o.d" -o ${OBJECTDIR}/_ext/1236907501/tfm.o ../../wolfssl-3.7.0/wolfcrypt/src/tfm.c  
	
${OBJECTDIR}/_ext/1236907501/w_random.o: ../../wolfssl-3.7.0/wolfcrypt/src/w_random.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/w_random.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/w_random.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/w_random.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/w_random.o.d" -o ${OBJECTDIR}/_ext/1236907501/w_random.o ../../wolfssl-3.7.0/wolfcrypt/src/w_random.c  
	
${OBJECTDIR}/_ext/1236907501/w_rsa.o: ../../wolfssl-3.7.0/wolfcrypt/src/w_rsa.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/w_rsa.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/w_rsa.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/w_rsa.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/w_rsa.o.d" -o ${OBJECTDIR}/_ext/1236907501/w_rsa.o ../../wolfssl-3.7.0/wolfcrypt/src/w_rsa.c  
	
${OBJECTDIR}/_ext/1236907501/wc_encrypt.o: ../../wolfssl-3.7.0/wolfcrypt/src/wc_encrypt.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/wc_encrypt.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/wc_encrypt.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/wc_encrypt.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/wc_encrypt.o.d" -o ${OBJECTDIR}/_ext/1236907501/wc_encrypt.o ../../wolfssl-3.7.0/wolfcrypt/src/wc_encrypt.c  
	
${OBJECTDIR}/_ext/1236907501/wc_port.o: ../../wolfssl-3.7.0/wolfcrypt/src/wc_port.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/wc_port.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/wc_port.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1236907501/wc_port.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1236907501/wc_port.o.d" -o ${OBJECTDIR}/_ext/1236907501/wc_port.o ../../wolfssl-3.7.0/wolfcrypt/src/wc_port.c  
	
${OBJECTDIR}/_ext/310630624/crl.o: ../../wolfssl-3.7.0/src/crl.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/310630624" 
	@${RM} ${OBJECTDIR}/_ext/310630624/crl.o.d 
	@${RM} ${OBJECTDIR}/_ext/310630624/crl.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/310630624/crl.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/310630624/crl.o.d" -o ${OBJECTDIR}/_ext/310630624/crl.o ../../wolfssl-3.7.0/src/crl.c  
	
${OBJECTDIR}/_ext/310630624/internal.o: ../../wolfssl-3.7.0/src/internal.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/310630624" 
	@${RM} ${OBJECTDIR}/_ext/310630624/internal.o.d 
	@${RM} ${OBJECTDIR}/_ext/310630624/internal.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/310630624/internal.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/310630624/internal.o.d" -o ${OBJECTDIR}/_ext/310630624/internal.o ../../wolfssl-3.7.0/src/internal.c  
	
${OBJECTDIR}/_ext/310630624/io.o: ../../wolfssl-3.7.0/src/io.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/310630624" 
	@${RM} ${OBJECTDIR}/_ext/310630624/io.o.d 
	@${RM} ${OBJECTDIR}/_ext/310630624/io.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/310630624/io.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/310630624/io.o.d" -o ${OBJECTDIR}/_ext/310630624/io.o ../../wolfssl-3.7.0/src/io.c  
	
${OBJECTDIR}/_ext/310630624/keys.o: ../../wolfssl-3.7.0/src/keys.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/310630624" 
	@${RM} ${OBJECTDIR}/_ext/310630624/keys.o.d 
	@${RM} ${OBJECTDIR}/_ext/310630624/keys.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/310630624/keys.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/310630624/keys.o.d" -o ${OBJECTDIR}/_ext/310630624/keys.o ../../wolfssl-3.7.0/src/keys.c  
	
${OBJECTDIR}/_ext/310630624/ocsp.o: ../../wolfssl-3.7.0/src/ocsp.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/310630624" 
	@${RM} ${OBJECTDIR}/_ext/310630624/ocsp.o.d 
	@${RM} ${OBJECTDIR}/_ext/310630624/ocsp.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/310630624/ocsp.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/310630624/ocsp.o.d" -o ${OBJECTDIR}/_ext/310630624/ocsp.o ../../wolfssl-3.7.0/src/ocsp.c  
	
${OBJECTDIR}/_ext/310630624/sniffer.o: ../../wolfssl-3.7.0/src/sniffer.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/310630624" 
	@${RM} ${OBJECTDIR}/_ext/310630624/sniffer.o.d 
	@${RM} ${OBJECTDIR}/_ext/310630624/sniffer.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/310630624/sniffer.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/310630624/sniffer.o.d" -o ${OBJECTDIR}/_ext/310630624/sniffer.o ../../wolfssl-3.7.0/src/sniffer.c  
	
${OBJECTDIR}/_ext/310630624/tls.o: ../../wolfssl-3.7.0/src/tls.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/310630624" 
	@${RM} ${OBJECTDIR}/_ext/310630624/tls.o.d 
	@${RM} ${OBJECTDIR}/_ext/310630624/tls.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/310630624/tls.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/310630624/tls.o.d" -o ${OBJECTDIR}/_ext/310630624/tls.o ../../wolfssl-3.7.0/src/tls.c  
	
${OBJECTDIR}/_ext/310630624/w_ssl.o: ../../wolfssl-3.7.0/src/w_ssl.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/310630624" 
	@${RM} ${OBJECTDIR}/_ext/310630624/w_ssl.o.d 
	@${RM} ${OBJECTDIR}/_ext/310630624/w_ssl.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/310630624/w_ssl.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/310630624/w_ssl.o.d" -o ${OBJECTDIR}/_ext/310630624/w_ssl.o ../../wolfssl-3.7.0/src/w_ssl.c  
	
${OBJECTDIR}/_ext/1472/CustomHTTPApp.o: ../CustomHTTPApp.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1472" 
	@${RM} ${OBJECTDIR}/_ext/1472/CustomHTTPApp.o.d 
	@${RM} ${OBJECTDIR}/_ext/1472/CustomHTTPApp.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1472/CustomHTTPApp.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O2 -MMD -MF "${OBJECTDIR}/_ext/1472/CustomHTTPApp.o.d" -o ${OBJECTDIR}/_ext/1472/CustomHTTPApp.o ../CustomHTTPApp.c  
	
${OBJECTDIR}/_ext/1472/CustomSNMPApp.o: ../CustomSNMPApp.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1472" 
	@${RM} ${OBJECTDIR}/_ext/1472/CustomSNMPApp.o.d 
	@${RM} ${OBJECTDIR}/_ext/1472/CustomSNMPApp.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1472/CustomSNMPApp.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O2 -MMD -MF "${OBJECTDIR}/_ext/1472/CustomSNMPApp.o.d" -o ${OBJECTDIR}/_ext/1472/CustomSNMPApp.o ../CustomSNMPApp.c  
	
${OBJECTDIR}/_ext/1472/Main.o: ../Main.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1472" 
	@${RM} ${OBJECTDIR}/_ext/1472/Main.o.d 
	@${RM} ${OBJECTDIR}/_ext/1472/Main.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1472/Main.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MMD -MF "${OBJECTDIR}/_ext/1472/Main.o.d" -o ${OBJECTDIR}/_ext/1472/Main.o ../Main.c  
	
${OBJECTDIR}/_ext/1472/SMTPApp.o: ../SMTPApp.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1472" 
	@${RM} ${OBJECTDIR}/_ext/1472/SMTPApp.o.d 
	@${RM} ${OBJECTDIR}/_ext/1472/SMTPApp.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1472/SMTPApp.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1472/SMTPApp.o.d" -o ${OBJECTDIR}/_ext/1472/SMTPApp.o ../SMTPApp.c  
	
${OBJECTDIR}/_ext/1472/CustomSSLCert.o: ../CustomSSLCert.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1472" 
	@${RM} ${OBJECTDIR}/_ext/1472/CustomSSLCert.o.d 
	@${RM} ${OBJECTDIR}/_ext/1472/CustomSSLCert.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1472/CustomSSLCert.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O1 -MMD -MF "${OBJECTDIR}/_ext/1472/CustomSSLCert.o.d" -o ${OBJECTDIR}/_ext/1472/CustomSSLCert.o ../CustomSSLCert.c  
	
${OBJECTDIR}/_ext/1472/GenericTCPServer.o: ../GenericTCPServer.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1472" 
	@${RM} ${OBJECTDIR}/_ext/1472/GenericTCPServer.o.d 
	@${RM} ${OBJECTDIR}/_ext/1472/GenericTCPServer.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1472/GenericTCPServer.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O2 -MMD -MF "${OBJECTDIR}/_ext/1472/GenericTCPServer.o.d" -o ${OBJECTDIR}/_ext/1472/GenericTCPServer.o ../GenericTCPServer.c  
	
${OBJECTDIR}/_ext/1472/UDPMulticastServer.o: ../UDPMulticastServer.c  nbproject/Makefile-${CND_CONF}.mk
	@${MKDIR} "${OBJECTDIR}/_ext/1472" 
	@${RM} ${OBJECTDIR}/_ext/1472/UDPMulticastServer.o.d 
	@${RM} ${OBJECTDIR}/_ext/1472/UDPMulticastServer.o 
	@${FIXDEPS} "${OBJECTDIR}/_ext/1472/UDPMulticastServer.o.d" $(SILENT) -rsi ${MP_CC_DIR}../ -c ${MP_CC} $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../../../../PIC32_INPUT/Microchip/Include" -I"../Configs" -I"../../Microchip/Include/TCPIP_Stack" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -O2 -MMD -MF "${OBJECTDIR}/_ext/1472/UDPMulticastServer.o.d" -o ${OBJECTDIR}/_ext/1472/UDPMulticastServer.o ../UDPMulticastServer.c  
	
endif

# ------------------------------------------------------------------------------------
# Rules for buildStep: link
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
dist/${CND_CONF}/${IMAGE_TYPE}/PIC32_OUTPUT_8CH_TLS_DNP.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}: ${OBJECTFILES}  nbproject/Makefile-${CND_CONF}.mk  ../../Microchip/TCPIP_Stack/AES_PIC32MX.a ../../Microchip/TCPIP_Stack/BigInt_helper_coff.a ../../Microchip/TCPIP_Stack/BigInt_helper_elf.a  ../../linker_scripts/app_32MX795F512L.ld
	@${MKDIR} dist/${CND_CONF}/${IMAGE_TYPE} 
	${MP_CC} $(MP_EXTRA_LD_PRE)  -mdebugger -D__MPLAB_DEBUGGER_ICD3=1 -mprocessor=$(MP_PROCESSOR_OPTION)  -o dist/${CND_CONF}/${IMAGE_TYPE}/PIC32_OUTPUT_8CH_TLS_DNP.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX} ${OBJECTFILES_QUOTED_IF_SPACED}   ..\..\Microchip\TCPIP_Stack\AES_PIC32MX.a ..\..\Microchip\TCPIP_Stack\BigInt_helper_coff.a ..\..\Microchip\TCPIP_Stack\BigInt_helper_elf.a    -Wl,--defsym=__MPLAB_BUILD=1$(MP_EXTRA_LD_POST)$(MP_LINKER_FILE_OPTION),--defsym=__ICD2RAM=1,--defsym=__MPLAB_DEBUG=1,--defsym=__DEBUG=1,--defsym=__MPLAB_DEBUGGER_ICD3=1,--defsym=_min_heap_size=92160,--defsym=_min_stack_size=4096,--no-check-sections,--gc-sections,-L"..",-L".",-Map="${DISTDIR}/PIC32_INPUT.X.${IMAGE_TYPE}.map" 
else
dist/${CND_CONF}/${IMAGE_TYPE}/PIC32_OUTPUT_8CH_TLS_DNP.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}: ${OBJECTFILES}  nbproject/Makefile-${CND_CONF}.mk  ../../Microchip/TCPIP_Stack/AES_PIC32MX.a ../../Microchip/TCPIP_Stack/BigInt_helper_coff.a ../../Microchip/TCPIP_Stack/BigInt_helper_elf.a ../../linker_scripts/app_32MX795F512L.ld
	@${MKDIR} dist/${CND_CONF}/${IMAGE_TYPE} 
	${MP_CC} $(MP_EXTRA_LD_PRE)  -mprocessor=$(MP_PROCESSOR_OPTION)  -o dist/${CND_CONF}/${IMAGE_TYPE}/PIC32_OUTPUT_8CH_TLS_DNP.X.${IMAGE_TYPE}.${DEBUGGABLE_SUFFIX} ${OBJECTFILES_QUOTED_IF_SPACED}   ..\..\Microchip\TCPIP_Stack\AES_PIC32MX.a ..\..\Microchip\TCPIP_Stack\BigInt_helper_coff.a ..\..\Microchip\TCPIP_Stack\BigInt_helper_elf.a    -Wl,--defsym=__MPLAB_BUILD=1$(MP_EXTRA_LD_POST)$(MP_LINKER_FILE_OPTION),--defsym=_min_heap_size=92160,--defsym=_min_stack_size=4096,--no-check-sections,--gc-sections,-L"..",-L".",-Map="${DISTDIR}/PIC32_INPUT.X.${IMAGE_TYPE}.map"
	${MP_CC_DIR}\\pic32-bin2hex dist/${CND_CONF}/${IMAGE_TYPE}/PIC32_OUTPUT_8CH_TLS_DNP.X.${IMAGE_TYPE}.${DEBUGGABLE_SUFFIX}  
endif


# Subprojects
.build-subprojects:


# Subprojects
.clean-subprojects:

# Clean Targets
.clean-conf: ${CLEAN_SUBPROJECTS}
	${RM} -r build/default
	${RM} -r dist/default

# Enable dependency checking
.dep.inc: .depcheck-impl

DEPFILES=$(shell mplabwildcard ${POSSIBLE_DEPFILES})
ifneq (${DEPFILES},)
include ${DEPFILES}
endif
