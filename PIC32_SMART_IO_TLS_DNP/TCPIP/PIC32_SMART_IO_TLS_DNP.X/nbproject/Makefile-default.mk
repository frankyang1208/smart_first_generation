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
FINAL_IMAGE=dist/${CND_CONF}/${IMAGE_TYPE}/PIC32_SMART_IO_TLS_DNP.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}
else
IMAGE_TYPE=production
OUTPUT_SUFFIX=hex
DEBUGGABLE_SUFFIX=elf
FINAL_IMAGE=dist/${CND_CONF}/${IMAGE_TYPE}/PIC32_SMART_IO_TLS_DNP.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}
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
SOURCEFILES_QUOTED_IF_SPACED=../../Microchip/TCPIP_Stack/ARCFOUR.c ../../Microchip/TCPIP_Stack/ARP.c ../../Microchip/TCPIP_Stack/Announce.c ../../Microchip/TCPIP_Stack/AutoIP.c ../../Microchip/TCPIP_Stack/BerkeleyAPI.c ../../Microchip/TCPIP_Stack/BigInt.c ../../Microchip/TCPIP_Stack/BigInt_helper_PIC32.S ../../Microchip/TCPIP_Stack/DHCP.c ../../Microchip/TCPIP_Stack/DHCPs.c ../../Microchip/TCPIP_Stack/DNS.c ../../Microchip/TCPIP_Stack/DNSs.c ../../Microchip/TCPIP_Stack/Delay.c ../../Microchip/TCPIP_Stack/DynDNS.c ../../Microchip/TCPIP_Stack/ENCX24J600.c ../../Microchip/TCPIP_Stack/FileSystem.c ../../Microchip/TCPIP_Stack/HTTP2.c ../../Microchip/TCPIP_Stack/Hashes.c ../../Microchip/TCPIP_Stack/Helpers.c ../../Microchip/TCPIP_Stack/ICMP.c ../../Microchip/TCPIP_Stack/IGMPV2.c ../../Microchip/TCPIP_Stack/IP.c ../../Microchip/TCPIP_Stack/MODBUSTCPServer.c ../../Microchip/TCPIP_Stack/MPFS2.c ../../Microchip/TCPIP_Stack/NBNS.c ../../Microchip/TCPIP_Stack/RSA.c ../../Microchip/TCPIP_Stack/Random.c ../../Microchip/TCPIP_Stack/Reboot.c ../../Microchip/TCPIP_Stack/SMTP.c ../../Microchip/TCPIP_Stack/SNMP.c ../../Microchip/TCPIP_Stack/SNMPv3.c ../../Microchip/TCPIP_Stack/SNMPv3USM.c ../../Microchip/TCPIP_Stack/SNTP.c ../../Microchip/TCPIP_Stack/SPIEEPROM.c ../../Microchip/TCPIP_Stack/SSL.c ../../Microchip/TCPIP_Stack/StackTsk.c ../../Microchip/TCPIP_Stack/TCP.c ../../Microchip/TCPIP_Stack/Tick.c ../../Microchip/TCPIP_Stack/UDP.c ../../Microchip/TCPIP_Stack/dnpv3.c ../../wolfssl-3.7.0/wolfcrypt/src/aes.c ../../wolfssl-3.7.0/wolfcrypt/src/arc4.c ../../wolfssl-3.7.0/wolfcrypt/src/asm.c ../../wolfssl-3.7.0/wolfcrypt/src/asn.c ../../wolfssl-3.7.0/wolfcrypt/src/blake2b.c ../../wolfssl-3.7.0/wolfcrypt/src/camellia.c ../../wolfssl-3.7.0/wolfcrypt/src/chacha.c ../../wolfssl-3.7.0/wolfcrypt/src/chacha20_poly1305.c ../../wolfssl-3.7.0/wolfcrypt/src/coding.c ../../wolfssl-3.7.0/wolfcrypt/src/compress.c ../../wolfssl-3.7.0/wolfcrypt/src/curve25519.c ../../wolfssl-3.7.0/wolfcrypt/src/des3.c ../../wolfssl-3.7.0/wolfcrypt/src/dh.c ../../wolfssl-3.7.0/wolfcrypt/src/dsa.c ../../wolfssl-3.7.0/wolfcrypt/src/ecc.c ../../wolfssl-3.7.0/wolfcrypt/src/ecc_fp.c ../../wolfssl-3.7.0/wolfcrypt/src/ed25519.c ../../wolfssl-3.7.0/wolfcrypt/src/error.c ../../wolfssl-3.7.0/wolfcrypt/src/fe_low_mem.c ../../wolfssl-3.7.0/wolfcrypt/src/fe_operations.c ../../wolfssl-3.7.0/wolfcrypt/src/ge_low_mem.c ../../wolfssl-3.7.0/wolfcrypt/src/ge_operations.c ../../wolfssl-3.7.0/wolfcrypt/src/hash.c ../../wolfssl-3.7.0/wolfcrypt/src/hc128.c ../../wolfssl-3.7.0/wolfcrypt/src/hmac.c ../../wolfssl-3.7.0/wolfcrypt/src/idea.c ../../wolfssl-3.7.0/wolfcrypt/src/integer.c ../../wolfssl-3.7.0/wolfcrypt/src/logging.c ../../wolfssl-3.7.0/wolfcrypt/src/md2.c ../../wolfssl-3.7.0/wolfcrypt/src/md4.c ../../wolfssl-3.7.0/wolfcrypt/src/md5.c ../../wolfssl-3.7.0/wolfcrypt/src/memory.c ../../wolfssl-3.7.0/wolfcrypt/src/misc.c ../../wolfssl-3.7.0/wolfcrypt/src/pkcs7.c ../../wolfssl-3.7.0/wolfcrypt/src/poly1305.c ../../wolfssl-3.7.0/wolfcrypt/src/pwdbased.c ../../wolfssl-3.7.0/wolfcrypt/src/rabbit.c ../../wolfssl-3.7.0/wolfcrypt/src/ripemd.c ../../wolfssl-3.7.0/wolfcrypt/src/sha.c ../../wolfssl-3.7.0/wolfcrypt/src/sha256.c ../../wolfssl-3.7.0/wolfcrypt/src/sha512.c ../../wolfssl-3.7.0/wolfcrypt/src/srp.c ../../wolfssl-3.7.0/wolfcrypt/src/tfm.c ../../wolfssl-3.7.0/wolfcrypt/src/w_random.c ../../wolfssl-3.7.0/wolfcrypt/src/w_rsa.c ../../wolfssl-3.7.0/wolfcrypt/src/wc_encrypt.c ../../wolfssl-3.7.0/wolfcrypt/src/wc_port.c ../../wolfssl-3.7.0/src/crl.c ../../wolfssl-3.7.0/src/internal.c ../../wolfssl-3.7.0/src/io.c ../../wolfssl-3.7.0/src/keys.c ../../wolfssl-3.7.0/src/ocsp.c ../../wolfssl-3.7.0/src/tls.c ../../wolfssl-3.7.0/src/w_ssl.c ../CustomHTTPApp.c ../CustomSNMPApp.c ../Main.c ../SMTPApp.c ../CustomSSLCert.c ../GenericTCPServer.c ../UDPMulticastServer.c ../BerkeleyTCPClient.c ../UDPMulticastClient.c

# Object Files Quoted if spaced
OBJECTFILES_QUOTED_IF_SPACED=${OBJECTDIR}/_ext/507866066/ARCFOUR.o ${OBJECTDIR}/_ext/507866066/ARP.o ${OBJECTDIR}/_ext/507866066/Announce.o ${OBJECTDIR}/_ext/507866066/AutoIP.o ${OBJECTDIR}/_ext/507866066/BerkeleyAPI.o ${OBJECTDIR}/_ext/507866066/BigInt.o ${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o ${OBJECTDIR}/_ext/507866066/DHCP.o ${OBJECTDIR}/_ext/507866066/DHCPs.o ${OBJECTDIR}/_ext/507866066/DNS.o ${OBJECTDIR}/_ext/507866066/DNSs.o ${OBJECTDIR}/_ext/507866066/Delay.o ${OBJECTDIR}/_ext/507866066/DynDNS.o ${OBJECTDIR}/_ext/507866066/ENCX24J600.o ${OBJECTDIR}/_ext/507866066/FileSystem.o ${OBJECTDIR}/_ext/507866066/HTTP2.o ${OBJECTDIR}/_ext/507866066/Hashes.o ${OBJECTDIR}/_ext/507866066/Helpers.o ${OBJECTDIR}/_ext/507866066/ICMP.o ${OBJECTDIR}/_ext/507866066/IGMPV2.o ${OBJECTDIR}/_ext/507866066/IP.o ${OBJECTDIR}/_ext/507866066/MODBUSTCPServer.o ${OBJECTDIR}/_ext/507866066/MPFS2.o ${OBJECTDIR}/_ext/507866066/NBNS.o ${OBJECTDIR}/_ext/507866066/RSA.o ${OBJECTDIR}/_ext/507866066/Random.o ${OBJECTDIR}/_ext/507866066/Reboot.o ${OBJECTDIR}/_ext/507866066/SMTP.o ${OBJECTDIR}/_ext/507866066/SNMP.o ${OBJECTDIR}/_ext/507866066/SNMPv3.o ${OBJECTDIR}/_ext/507866066/SNMPv3USM.o ${OBJECTDIR}/_ext/507866066/SNTP.o ${OBJECTDIR}/_ext/507866066/SPIEEPROM.o ${OBJECTDIR}/_ext/507866066/SSL.o ${OBJECTDIR}/_ext/507866066/StackTsk.o ${OBJECTDIR}/_ext/507866066/TCP.o ${OBJECTDIR}/_ext/507866066/Tick.o ${OBJECTDIR}/_ext/507866066/UDP.o ${OBJECTDIR}/_ext/507866066/dnpv3.o ${OBJECTDIR}/_ext/1236907501/aes.o ${OBJECTDIR}/_ext/1236907501/arc4.o ${OBJECTDIR}/_ext/1236907501/asm.o ${OBJECTDIR}/_ext/1236907501/asn.o ${OBJECTDIR}/_ext/1236907501/blake2b.o ${OBJECTDIR}/_ext/1236907501/camellia.o ${OBJECTDIR}/_ext/1236907501/chacha.o ${OBJECTDIR}/_ext/1236907501/chacha20_poly1305.o ${OBJECTDIR}/_ext/1236907501/coding.o ${OBJECTDIR}/_ext/1236907501/compress.o ${OBJECTDIR}/_ext/1236907501/curve25519.o ${OBJECTDIR}/_ext/1236907501/des3.o ${OBJECTDIR}/_ext/1236907501/dh.o ${OBJECTDIR}/_ext/1236907501/dsa.o ${OBJECTDIR}/_ext/1236907501/ecc.o ${OBJECTDIR}/_ext/1236907501/ecc_fp.o ${OBJECTDIR}/_ext/1236907501/ed25519.o ${OBJECTDIR}/_ext/1236907501/error.o ${OBJECTDIR}/_ext/1236907501/fe_low_mem.o ${OBJECTDIR}/_ext/1236907501/fe_operations.o ${OBJECTDIR}/_ext/1236907501/ge_low_mem.o ${OBJECTDIR}/_ext/1236907501/ge_operations.o ${OBJECTDIR}/_ext/1236907501/hash.o ${OBJECTDIR}/_ext/1236907501/hc128.o ${OBJECTDIR}/_ext/1236907501/hmac.o ${OBJECTDIR}/_ext/1236907501/idea.o ${OBJECTDIR}/_ext/1236907501/integer.o ${OBJECTDIR}/_ext/1236907501/logging.o ${OBJECTDIR}/_ext/1236907501/md2.o ${OBJECTDIR}/_ext/1236907501/md4.o ${OBJECTDIR}/_ext/1236907501/md5.o ${OBJECTDIR}/_ext/1236907501/memory.o ${OBJECTDIR}/_ext/1236907501/misc.o ${OBJECTDIR}/_ext/1236907501/pkcs7.o ${OBJECTDIR}/_ext/1236907501/poly1305.o ${OBJECTDIR}/_ext/1236907501/pwdbased.o ${OBJECTDIR}/_ext/1236907501/rabbit.o ${OBJECTDIR}/_ext/1236907501/ripemd.o ${OBJECTDIR}/_ext/1236907501/sha.o ${OBJECTDIR}/_ext/1236907501/sha256.o ${OBJECTDIR}/_ext/1236907501/sha512.o ${OBJECTDIR}/_ext/1236907501/srp.o ${OBJECTDIR}/_ext/1236907501/tfm.o ${OBJECTDIR}/_ext/1236907501/w_random.o ${OBJECTDIR}/_ext/1236907501/w_rsa.o ${OBJECTDIR}/_ext/1236907501/wc_encrypt.o ${OBJECTDIR}/_ext/1236907501/wc_port.o ${OBJECTDIR}/_ext/310630624/crl.o ${OBJECTDIR}/_ext/310630624/internal.o ${OBJECTDIR}/_ext/310630624/io.o ${OBJECTDIR}/_ext/310630624/keys.o ${OBJECTDIR}/_ext/310630624/ocsp.o ${OBJECTDIR}/_ext/310630624/tls.o ${OBJECTDIR}/_ext/310630624/w_ssl.o ${OBJECTDIR}/_ext/1472/CustomHTTPApp.o ${OBJECTDIR}/_ext/1472/CustomSNMPApp.o ${OBJECTDIR}/_ext/1472/Main.o ${OBJECTDIR}/_ext/1472/SMTPApp.o ${OBJECTDIR}/_ext/1472/CustomSSLCert.o ${OBJECTDIR}/_ext/1472/GenericTCPServer.o ${OBJECTDIR}/_ext/1472/UDPMulticastServer.o ${OBJECTDIR}/_ext/1472/BerkeleyTCPClient.o ${OBJECTDIR}/_ext/1472/UDPMulticastClient.o
POSSIBLE_DEPFILES=${OBJECTDIR}/_ext/507866066/ARCFOUR.o.d ${OBJECTDIR}/_ext/507866066/ARP.o.d ${OBJECTDIR}/_ext/507866066/Announce.o.d ${OBJECTDIR}/_ext/507866066/AutoIP.o.d ${OBJECTDIR}/_ext/507866066/BerkeleyAPI.o.d ${OBJECTDIR}/_ext/507866066/BigInt.o.d ${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o.d ${OBJECTDIR}/_ext/507866066/DHCP.o.d ${OBJECTDIR}/_ext/507866066/DHCPs.o.d ${OBJECTDIR}/_ext/507866066/DNS.o.d ${OBJECTDIR}/_ext/507866066/DNSs.o.d ${OBJECTDIR}/_ext/507866066/Delay.o.d ${OBJECTDIR}/_ext/507866066/DynDNS.o.d ${OBJECTDIR}/_ext/507866066/ENCX24J600.o.d ${OBJECTDIR}/_ext/507866066/FileSystem.o.d ${OBJECTDIR}/_ext/507866066/HTTP2.o.d ${OBJECTDIR}/_ext/507866066/Hashes.o.d ${OBJECTDIR}/_ext/507866066/Helpers.o.d ${OBJECTDIR}/_ext/507866066/ICMP.o.d ${OBJECTDIR}/_ext/507866066/IGMPV2.o.d ${OBJECTDIR}/_ext/507866066/IP.o.d ${OBJECTDIR}/_ext/507866066/MODBUSTCPServer.o.d ${OBJECTDIR}/_ext/507866066/MPFS2.o.d ${OBJECTDIR}/_ext/507866066/NBNS.o.d ${OBJECTDIR}/_ext/507866066/RSA.o.d ${OBJECTDIR}/_ext/507866066/Random.o.d ${OBJECTDIR}/_ext/507866066/Reboot.o.d ${OBJECTDIR}/_ext/507866066/SMTP.o.d ${OBJECTDIR}/_ext/507866066/SNMP.o.d ${OBJECTDIR}/_ext/507866066/SNMPv3.o.d ${OBJECTDIR}/_ext/507866066/SNMPv3USM.o.d ${OBJECTDIR}/_ext/507866066/SNTP.o.d ${OBJECTDIR}/_ext/507866066/SPIEEPROM.o.d ${OBJECTDIR}/_ext/507866066/SSL.o.d ${OBJECTDIR}/_ext/507866066/StackTsk.o.d ${OBJECTDIR}/_ext/507866066/TCP.o.d ${OBJECTDIR}/_ext/507866066/Tick.o.d ${OBJECTDIR}/_ext/507866066/UDP.o.d ${OBJECTDIR}/_ext/507866066/dnpv3.o.d ${OBJECTDIR}/_ext/1236907501/aes.o.d ${OBJECTDIR}/_ext/1236907501/arc4.o.d ${OBJECTDIR}/_ext/1236907501/asm.o.d ${OBJECTDIR}/_ext/1236907501/asn.o.d ${OBJECTDIR}/_ext/1236907501/blake2b.o.d ${OBJECTDIR}/_ext/1236907501/camellia.o.d ${OBJECTDIR}/_ext/1236907501/chacha.o.d ${OBJECTDIR}/_ext/1236907501/chacha20_poly1305.o.d ${OBJECTDIR}/_ext/1236907501/coding.o.d ${OBJECTDIR}/_ext/1236907501/compress.o.d ${OBJECTDIR}/_ext/1236907501/curve25519.o.d ${OBJECTDIR}/_ext/1236907501/des3.o.d ${OBJECTDIR}/_ext/1236907501/dh.o.d ${OBJECTDIR}/_ext/1236907501/dsa.o.d ${OBJECTDIR}/_ext/1236907501/ecc.o.d ${OBJECTDIR}/_ext/1236907501/ecc_fp.o.d ${OBJECTDIR}/_ext/1236907501/ed25519.o.d ${OBJECTDIR}/_ext/1236907501/error.o.d ${OBJECTDIR}/_ext/1236907501/fe_low_mem.o.d ${OBJECTDIR}/_ext/1236907501/fe_operations.o.d ${OBJECTDIR}/_ext/1236907501/ge_low_mem.o.d ${OBJECTDIR}/_ext/1236907501/ge_operations.o.d ${OBJECTDIR}/_ext/1236907501/hash.o.d ${OBJECTDIR}/_ext/1236907501/hc128.o.d ${OBJECTDIR}/_ext/1236907501/hmac.o.d ${OBJECTDIR}/_ext/1236907501/idea.o.d ${OBJECTDIR}/_ext/1236907501/integer.o.d ${OBJECTDIR}/_ext/1236907501/logging.o.d ${OBJECTDIR}/_ext/1236907501/md2.o.d ${OBJECTDIR}/_ext/1236907501/md4.o.d ${OBJECTDIR}/_ext/1236907501/md5.o.d ${OBJECTDIR}/_ext/1236907501/memory.o.d ${OBJECTDIR}/_ext/1236907501/misc.o.d ${OBJECTDIR}/_ext/1236907501/pkcs7.o.d ${OBJECTDIR}/_ext/1236907501/poly1305.o.d ${OBJECTDIR}/_ext/1236907501/pwdbased.o.d ${OBJECTDIR}/_ext/1236907501/rabbit.o.d ${OBJECTDIR}/_ext/1236907501/ripemd.o.d ${OBJECTDIR}/_ext/1236907501/sha.o.d ${OBJECTDIR}/_ext/1236907501/sha256.o.d ${OBJECTDIR}/_ext/1236907501/sha512.o.d ${OBJECTDIR}/_ext/1236907501/srp.o.d ${OBJECTDIR}/_ext/1236907501/tfm.o.d ${OBJECTDIR}/_ext/1236907501/w_random.o.d ${OBJECTDIR}/_ext/1236907501/w_rsa.o.d ${OBJECTDIR}/_ext/1236907501/wc_encrypt.o.d ${OBJECTDIR}/_ext/1236907501/wc_port.o.d ${OBJECTDIR}/_ext/310630624/crl.o.d ${OBJECTDIR}/_ext/310630624/internal.o.d ${OBJECTDIR}/_ext/310630624/io.o.d ${OBJECTDIR}/_ext/310630624/keys.o.d ${OBJECTDIR}/_ext/310630624/ocsp.o.d ${OBJECTDIR}/_ext/310630624/tls.o.d ${OBJECTDIR}/_ext/310630624/w_ssl.o.d ${OBJECTDIR}/_ext/1472/CustomHTTPApp.o.d ${OBJECTDIR}/_ext/1472/CustomSNMPApp.o.d ${OBJECTDIR}/_ext/1472/Main.o.d ${OBJECTDIR}/_ext/1472/SMTPApp.o.d ${OBJECTDIR}/_ext/1472/CustomSSLCert.o.d ${OBJECTDIR}/_ext/1472/GenericTCPServer.o.d ${OBJECTDIR}/_ext/1472/UDPMulticastServer.o.d ${OBJECTDIR}/_ext/1472/BerkeleyTCPClient.o.d ${OBJECTDIR}/_ext/1472/UDPMulticastClient.o.d

# Object Files
OBJECTFILES=${OBJECTDIR}/_ext/507866066/ARCFOUR.o ${OBJECTDIR}/_ext/507866066/ARP.o ${OBJECTDIR}/_ext/507866066/Announce.o ${OBJECTDIR}/_ext/507866066/AutoIP.o ${OBJECTDIR}/_ext/507866066/BerkeleyAPI.o ${OBJECTDIR}/_ext/507866066/BigInt.o ${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o ${OBJECTDIR}/_ext/507866066/DHCP.o ${OBJECTDIR}/_ext/507866066/DHCPs.o ${OBJECTDIR}/_ext/507866066/DNS.o ${OBJECTDIR}/_ext/507866066/DNSs.o ${OBJECTDIR}/_ext/507866066/Delay.o ${OBJECTDIR}/_ext/507866066/DynDNS.o ${OBJECTDIR}/_ext/507866066/ENCX24J600.o ${OBJECTDIR}/_ext/507866066/FileSystem.o ${OBJECTDIR}/_ext/507866066/HTTP2.o ${OBJECTDIR}/_ext/507866066/Hashes.o ${OBJECTDIR}/_ext/507866066/Helpers.o ${OBJECTDIR}/_ext/507866066/ICMP.o ${OBJECTDIR}/_ext/507866066/IGMPV2.o ${OBJECTDIR}/_ext/507866066/IP.o ${OBJECTDIR}/_ext/507866066/MODBUSTCPServer.o ${OBJECTDIR}/_ext/507866066/MPFS2.o ${OBJECTDIR}/_ext/507866066/NBNS.o ${OBJECTDIR}/_ext/507866066/RSA.o ${OBJECTDIR}/_ext/507866066/Random.o ${OBJECTDIR}/_ext/507866066/Reboot.o ${OBJECTDIR}/_ext/507866066/SMTP.o ${OBJECTDIR}/_ext/507866066/SNMP.o ${OBJECTDIR}/_ext/507866066/SNMPv3.o ${OBJECTDIR}/_ext/507866066/SNMPv3USM.o ${OBJECTDIR}/_ext/507866066/SNTP.o ${OBJECTDIR}/_ext/507866066/SPIEEPROM.o ${OBJECTDIR}/_ext/507866066/SSL.o ${OBJECTDIR}/_ext/507866066/StackTsk.o ${OBJECTDIR}/_ext/507866066/TCP.o ${OBJECTDIR}/_ext/507866066/Tick.o ${OBJECTDIR}/_ext/507866066/UDP.o ${OBJECTDIR}/_ext/507866066/dnpv3.o ${OBJECTDIR}/_ext/1236907501/aes.o ${OBJECTDIR}/_ext/1236907501/arc4.o ${OBJECTDIR}/_ext/1236907501/asm.o ${OBJECTDIR}/_ext/1236907501/asn.o ${OBJECTDIR}/_ext/1236907501/blake2b.o ${OBJECTDIR}/_ext/1236907501/camellia.o ${OBJECTDIR}/_ext/1236907501/chacha.o ${OBJECTDIR}/_ext/1236907501/chacha20_poly1305.o ${OBJECTDIR}/_ext/1236907501/coding.o ${OBJECTDIR}/_ext/1236907501/compress.o ${OBJECTDIR}/_ext/1236907501/curve25519.o ${OBJECTDIR}/_ext/1236907501/des3.o ${OBJECTDIR}/_ext/1236907501/dh.o ${OBJECTDIR}/_ext/1236907501/dsa.o ${OBJECTDIR}/_ext/1236907501/ecc.o ${OBJECTDIR}/_ext/1236907501/ecc_fp.o ${OBJECTDIR}/_ext/1236907501/ed25519.o ${OBJECTDIR}/_ext/1236907501/error.o ${OBJECTDIR}/_ext/1236907501/fe_low_mem.o ${OBJECTDIR}/_ext/1236907501/fe_operations.o ${OBJECTDIR}/_ext/1236907501/ge_low_mem.o ${OBJECTDIR}/_ext/1236907501/ge_operations.o ${OBJECTDIR}/_ext/1236907501/hash.o ${OBJECTDIR}/_ext/1236907501/hc128.o ${OBJECTDIR}/_ext/1236907501/hmac.o ${OBJECTDIR}/_ext/1236907501/idea.o ${OBJECTDIR}/_ext/1236907501/integer.o ${OBJECTDIR}/_ext/1236907501/logging.o ${OBJECTDIR}/_ext/1236907501/md2.o ${OBJECTDIR}/_ext/1236907501/md4.o ${OBJECTDIR}/_ext/1236907501/md5.o ${OBJECTDIR}/_ext/1236907501/memory.o ${OBJECTDIR}/_ext/1236907501/misc.o ${OBJECTDIR}/_ext/1236907501/pkcs7.o ${OBJECTDIR}/_ext/1236907501/poly1305.o ${OBJECTDIR}/_ext/1236907501/pwdbased.o ${OBJECTDIR}/_ext/1236907501/rabbit.o ${OBJECTDIR}/_ext/1236907501/ripemd.o ${OBJECTDIR}/_ext/1236907501/sha.o ${OBJECTDIR}/_ext/1236907501/sha256.o ${OBJECTDIR}/_ext/1236907501/sha512.o ${OBJECTDIR}/_ext/1236907501/srp.o ${OBJECTDIR}/_ext/1236907501/tfm.o ${OBJECTDIR}/_ext/1236907501/w_random.o ${OBJECTDIR}/_ext/1236907501/w_rsa.o ${OBJECTDIR}/_ext/1236907501/wc_encrypt.o ${OBJECTDIR}/_ext/1236907501/wc_port.o ${OBJECTDIR}/_ext/310630624/crl.o ${OBJECTDIR}/_ext/310630624/internal.o ${OBJECTDIR}/_ext/310630624/io.o ${OBJECTDIR}/_ext/310630624/keys.o ${OBJECTDIR}/_ext/310630624/ocsp.o ${OBJECTDIR}/_ext/310630624/tls.o ${OBJECTDIR}/_ext/310630624/w_ssl.o ${OBJECTDIR}/_ext/1472/CustomHTTPApp.o ${OBJECTDIR}/_ext/1472/CustomSNMPApp.o ${OBJECTDIR}/_ext/1472/Main.o ${OBJECTDIR}/_ext/1472/SMTPApp.o ${OBJECTDIR}/_ext/1472/CustomSSLCert.o ${OBJECTDIR}/_ext/1472/GenericTCPServer.o ${OBJECTDIR}/_ext/1472/UDPMulticastServer.o ${OBJECTDIR}/_ext/1472/BerkeleyTCPClient.o ${OBJECTDIR}/_ext/1472/UDPMulticastClient.o

# Source Files
SOURCEFILES=../../Microchip/TCPIP_Stack/ARCFOUR.c ../../Microchip/TCPIP_Stack/ARP.c ../../Microchip/TCPIP_Stack/Announce.c ../../Microchip/TCPIP_Stack/AutoIP.c ../../Microchip/TCPIP_Stack/BerkeleyAPI.c ../../Microchip/TCPIP_Stack/BigInt.c ../../Microchip/TCPIP_Stack/BigInt_helper_PIC32.S ../../Microchip/TCPIP_Stack/DHCP.c ../../Microchip/TCPIP_Stack/DHCPs.c ../../Microchip/TCPIP_Stack/DNS.c ../../Microchip/TCPIP_Stack/DNSs.c ../../Microchip/TCPIP_Stack/Delay.c ../../Microchip/TCPIP_Stack/DynDNS.c ../../Microchip/TCPIP_Stack/ENCX24J600.c ../../Microchip/TCPIP_Stack/FileSystem.c ../../Microchip/TCPIP_Stack/HTTP2.c ../../Microchip/TCPIP_Stack/Hashes.c ../../Microchip/TCPIP_Stack/Helpers.c ../../Microchip/TCPIP_Stack/ICMP.c ../../Microchip/TCPIP_Stack/IGMPV2.c ../../Microchip/TCPIP_Stack/IP.c ../../Microchip/TCPIP_Stack/MODBUSTCPServer.c ../../Microchip/TCPIP_Stack/MPFS2.c ../../Microchip/TCPIP_Stack/NBNS.c ../../Microchip/TCPIP_Stack/RSA.c ../../Microchip/TCPIP_Stack/Random.c ../../Microchip/TCPIP_Stack/Reboot.c ../../Microchip/TCPIP_Stack/SMTP.c ../../Microchip/TCPIP_Stack/SNMP.c ../../Microchip/TCPIP_Stack/SNMPv3.c ../../Microchip/TCPIP_Stack/SNMPv3USM.c ../../Microchip/TCPIP_Stack/SNTP.c ../../Microchip/TCPIP_Stack/SPIEEPROM.c ../../Microchip/TCPIP_Stack/SSL.c ../../Microchip/TCPIP_Stack/StackTsk.c ../../Microchip/TCPIP_Stack/TCP.c ../../Microchip/TCPIP_Stack/Tick.c ../../Microchip/TCPIP_Stack/UDP.c ../../Microchip/TCPIP_Stack/dnpv3.c ../../wolfssl-3.7.0/wolfcrypt/src/aes.c ../../wolfssl-3.7.0/wolfcrypt/src/arc4.c ../../wolfssl-3.7.0/wolfcrypt/src/asm.c ../../wolfssl-3.7.0/wolfcrypt/src/asn.c ../../wolfssl-3.7.0/wolfcrypt/src/blake2b.c ../../wolfssl-3.7.0/wolfcrypt/src/camellia.c ../../wolfssl-3.7.0/wolfcrypt/src/chacha.c ../../wolfssl-3.7.0/wolfcrypt/src/chacha20_poly1305.c ../../wolfssl-3.7.0/wolfcrypt/src/coding.c ../../wolfssl-3.7.0/wolfcrypt/src/compress.c ../../wolfssl-3.7.0/wolfcrypt/src/curve25519.c ../../wolfssl-3.7.0/wolfcrypt/src/des3.c ../../wolfssl-3.7.0/wolfcrypt/src/dh.c ../../wolfssl-3.7.0/wolfcrypt/src/dsa.c ../../wolfssl-3.7.0/wolfcrypt/src/ecc.c ../../wolfssl-3.7.0/wolfcrypt/src/ecc_fp.c ../../wolfssl-3.7.0/wolfcrypt/src/ed25519.c ../../wolfssl-3.7.0/wolfcrypt/src/error.c ../../wolfssl-3.7.0/wolfcrypt/src/fe_low_mem.c ../../wolfssl-3.7.0/wolfcrypt/src/fe_operations.c ../../wolfssl-3.7.0/wolfcrypt/src/ge_low_mem.c ../../wolfssl-3.7.0/wolfcrypt/src/ge_operations.c ../../wolfssl-3.7.0/wolfcrypt/src/hash.c ../../wolfssl-3.7.0/wolfcrypt/src/hc128.c ../../wolfssl-3.7.0/wolfcrypt/src/hmac.c ../../wolfssl-3.7.0/wolfcrypt/src/idea.c ../../wolfssl-3.7.0/wolfcrypt/src/integer.c ../../wolfssl-3.7.0/wolfcrypt/src/logging.c ../../wolfssl-3.7.0/wolfcrypt/src/md2.c ../../wolfssl-3.7.0/wolfcrypt/src/md4.c ../../wolfssl-3.7.0/wolfcrypt/src/md5.c ../../wolfssl-3.7.0/wolfcrypt/src/memory.c ../../wolfssl-3.7.0/wolfcrypt/src/misc.c ../../wolfssl-3.7.0/wolfcrypt/src/pkcs7.c ../../wolfssl-3.7.0/wolfcrypt/src/poly1305.c ../../wolfssl-3.7.0/wolfcrypt/src/pwdbased.c ../../wolfssl-3.7.0/wolfcrypt/src/rabbit.c ../../wolfssl-3.7.0/wolfcrypt/src/ripemd.c ../../wolfssl-3.7.0/wolfcrypt/src/sha.c ../../wolfssl-3.7.0/wolfcrypt/src/sha256.c ../../wolfssl-3.7.0/wolfcrypt/src/sha512.c ../../wolfssl-3.7.0/wolfcrypt/src/srp.c ../../wolfssl-3.7.0/wolfcrypt/src/tfm.c ../../wolfssl-3.7.0/wolfcrypt/src/w_random.c ../../wolfssl-3.7.0/wolfcrypt/src/w_rsa.c ../../wolfssl-3.7.0/wolfcrypt/src/wc_encrypt.c ../../wolfssl-3.7.0/wolfcrypt/src/wc_port.c ../../wolfssl-3.7.0/src/crl.c ../../wolfssl-3.7.0/src/internal.c ../../wolfssl-3.7.0/src/io.c ../../wolfssl-3.7.0/src/keys.c ../../wolfssl-3.7.0/src/ocsp.c ../../wolfssl-3.7.0/src/tls.c ../../wolfssl-3.7.0/src/w_ssl.c ../CustomHTTPApp.c ../CustomSNMPApp.c ../Main.c ../SMTPApp.c ../CustomSSLCert.c ../GenericTCPServer.c ../UDPMulticastServer.c ../BerkeleyTCPClient.c ../UDPMulticastClient.c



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
	${MAKE}  -f nbproject/Makefile-default.mk dist/${CND_CONF}/${IMAGE_TYPE}/PIC32_SMART_IO_TLS_DNP.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}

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
${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o: ../../Microchip/TCPIP_Stack/BigInt_helper_PIC32.S  .generated_files/flags/default/2f1fcac62e5ad33772f4ebc8fb8cd1d9cdc44321 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o 
	@${RM} ${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o.ok ${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o.err 
	${MP_CC} $(MP_EXTRA_AS_PRE)  -D__DEBUG  -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -MMD -MF "${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o.d"  -o ${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o ../../Microchip/TCPIP_Stack/BigInt_helper_PIC32.S  -DXPRJ_default=$(CND_CONF)    -Wa,--defsym=__MPLAB_BUILD=1$(MP_EXTRA_AS_POST),-MD="${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o.asm.d",--defsym=__ICD2RAM=1,--defsym=__MPLAB_DEBUG=1,--gdwarf-2,--defsym=__DEBUG=1,-I".." -I"." 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o.d" "${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o.asm.d" -t $(SILENT) -rsi ${MP_CC_DIR}../ 
	
else
${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o: ../../Microchip/TCPIP_Stack/BigInt_helper_PIC32.S  .generated_files/flags/default/5dd934c13944ffac753e2ee2c17ccd7e65f5194e .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o 
	@${RM} ${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o.ok ${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o.err 
	${MP_CC} $(MP_EXTRA_AS_PRE)  -c -mprocessor=$(MP_PROCESSOR_OPTION) -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -MMD -MF "${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o.d"  -o ${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o ../../Microchip/TCPIP_Stack/BigInt_helper_PIC32.S  -DXPRJ_default=$(CND_CONF)    -Wa,--defsym=__MPLAB_BUILD=1$(MP_EXTRA_AS_POST),-MD="${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o.asm.d",-I".." -I"." 
	@${FIXDEPS} "${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o.d" "${OBJECTDIR}/_ext/507866066/BigInt_helper_PIC32.o.asm.d" -t $(SILENT) -rsi ${MP_CC_DIR}../ 
	
endif

# ------------------------------------------------------------------------------------
# Rules for buildStep: compile
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
${OBJECTDIR}/_ext/507866066/ARCFOUR.o: ../../Microchip/TCPIP_Stack/ARCFOUR.c  .generated_files/flags/default/32203cf170685d7571aa27606759cd0a6e8ae7e4 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/ARCFOUR.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/ARCFOUR.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/ARCFOUR.o.d" -o ${OBJECTDIR}/_ext/507866066/ARCFOUR.o ../../Microchip/TCPIP_Stack/ARCFOUR.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/ARP.o: ../../Microchip/TCPIP_Stack/ARP.c  .generated_files/flags/default/b92691356aaefbc32e440188f8afb200b23b2c .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/ARP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/ARP.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/ARP.o.d" -o ${OBJECTDIR}/_ext/507866066/ARP.o ../../Microchip/TCPIP_Stack/ARP.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/Announce.o: ../../Microchip/TCPIP_Stack/Announce.c  .generated_files/flags/default/f6c44b97374feeeda0128796d95ff04cdf4674a0 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/Announce.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/Announce.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/Announce.o.d" -o ${OBJECTDIR}/_ext/507866066/Announce.o ../../Microchip/TCPIP_Stack/Announce.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/AutoIP.o: ../../Microchip/TCPIP_Stack/AutoIP.c  .generated_files/flags/default/df08077595709eacb80b2fda8afff7a5fe9d4631 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/AutoIP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/AutoIP.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/AutoIP.o.d" -o ${OBJECTDIR}/_ext/507866066/AutoIP.o ../../Microchip/TCPIP_Stack/AutoIP.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/BerkeleyAPI.o: ../../Microchip/TCPIP_Stack/BerkeleyAPI.c  .generated_files/flags/default/767e15a646e9ea93dcfb9dc1cc96dcf51daca2ca .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/BerkeleyAPI.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/BerkeleyAPI.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/BerkeleyAPI.o.d" -o ${OBJECTDIR}/_ext/507866066/BerkeleyAPI.o ../../Microchip/TCPIP_Stack/BerkeleyAPI.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/BigInt.o: ../../Microchip/TCPIP_Stack/BigInt.c  .generated_files/flags/default/419914bd91ebf4c96fb6412a070a4db8ea99c731 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/BigInt.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/BigInt.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/BigInt.o.d" -o ${OBJECTDIR}/_ext/507866066/BigInt.o ../../Microchip/TCPIP_Stack/BigInt.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/DHCP.o: ../../Microchip/TCPIP_Stack/DHCP.c  .generated_files/flags/default/b77b1f6a9291956c74cea3560966e17d268833c4 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/DHCP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/DHCP.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/DHCP.o.d" -o ${OBJECTDIR}/_ext/507866066/DHCP.o ../../Microchip/TCPIP_Stack/DHCP.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/DHCPs.o: ../../Microchip/TCPIP_Stack/DHCPs.c  .generated_files/flags/default/9448992e86d465f83a27884cf881cdbe5c66468c .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/DHCPs.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/DHCPs.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/DHCPs.o.d" -o ${OBJECTDIR}/_ext/507866066/DHCPs.o ../../Microchip/TCPIP_Stack/DHCPs.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/DNS.o: ../../Microchip/TCPIP_Stack/DNS.c  .generated_files/flags/default/4a4bec7138bcc92e063a855776bee84851a9d938 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/DNS.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/DNS.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/DNS.o.d" -o ${OBJECTDIR}/_ext/507866066/DNS.o ../../Microchip/TCPIP_Stack/DNS.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/DNSs.o: ../../Microchip/TCPIP_Stack/DNSs.c  .generated_files/flags/default/8579428de925ec3127138345dd17a1b2612ec22c .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/DNSs.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/DNSs.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/DNSs.o.d" -o ${OBJECTDIR}/_ext/507866066/DNSs.o ../../Microchip/TCPIP_Stack/DNSs.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/Delay.o: ../../Microchip/TCPIP_Stack/Delay.c  .generated_files/flags/default/867fde24f279f1ba70c57b6c30f32bb4d43f84fe .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/Delay.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/Delay.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/Delay.o.d" -o ${OBJECTDIR}/_ext/507866066/Delay.o ../../Microchip/TCPIP_Stack/Delay.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/DynDNS.o: ../../Microchip/TCPIP_Stack/DynDNS.c  .generated_files/flags/default/ee481d39c3b956b755d00d0b322ecaab039b353 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/DynDNS.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/DynDNS.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/DynDNS.o.d" -o ${OBJECTDIR}/_ext/507866066/DynDNS.o ../../Microchip/TCPIP_Stack/DynDNS.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/ENCX24J600.o: ../../Microchip/TCPIP_Stack/ENCX24J600.c  .generated_files/flags/default/cb7be8a9ffa59861fbbd5b0cd1b13ce1914df5f9 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/ENCX24J600.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/ENCX24J600.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/ENCX24J600.o.d" -o ${OBJECTDIR}/_ext/507866066/ENCX24J600.o ../../Microchip/TCPIP_Stack/ENCX24J600.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/FileSystem.o: ../../Microchip/TCPIP_Stack/FileSystem.c  .generated_files/flags/default/b9bd16754216d6f078c8701cfecb3504c2290607 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/FileSystem.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/FileSystem.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/FileSystem.o.d" -o ${OBJECTDIR}/_ext/507866066/FileSystem.o ../../Microchip/TCPIP_Stack/FileSystem.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/HTTP2.o: ../../Microchip/TCPIP_Stack/HTTP2.c  .generated_files/flags/default/69d3233876ffc4ca04d7a952b81ce5d078376788 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/HTTP2.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/HTTP2.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/HTTP2.o.d" -o ${OBJECTDIR}/_ext/507866066/HTTP2.o ../../Microchip/TCPIP_Stack/HTTP2.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/Hashes.o: ../../Microchip/TCPIP_Stack/Hashes.c  .generated_files/flags/default/4e75a7ce8a7d1599ce00bfa3634a931453a4c67f .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/Hashes.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/Hashes.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/Hashes.o.d" -o ${OBJECTDIR}/_ext/507866066/Hashes.o ../../Microchip/TCPIP_Stack/Hashes.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/Helpers.o: ../../Microchip/TCPIP_Stack/Helpers.c  .generated_files/flags/default/4f010304f1c9ab094d91ca2b9675353a3dcd78d .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/Helpers.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/Helpers.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/Helpers.o.d" -o ${OBJECTDIR}/_ext/507866066/Helpers.o ../../Microchip/TCPIP_Stack/Helpers.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/ICMP.o: ../../Microchip/TCPIP_Stack/ICMP.c  .generated_files/flags/default/63305b1f231e136f06861eb9c7241280e7e08a65 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/ICMP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/ICMP.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/ICMP.o.d" -o ${OBJECTDIR}/_ext/507866066/ICMP.o ../../Microchip/TCPIP_Stack/ICMP.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/IGMPV2.o: ../../Microchip/TCPIP_Stack/IGMPV2.c  .generated_files/flags/default/114e14fa24ca47bbec1c3b7938c754a56b55bfdb .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/IGMPV2.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/IGMPV2.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/IGMPV2.o.d" -o ${OBJECTDIR}/_ext/507866066/IGMPV2.o ../../Microchip/TCPIP_Stack/IGMPV2.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/IP.o: ../../Microchip/TCPIP_Stack/IP.c  .generated_files/flags/default/55d7d96a4e93661100d0a75060f6ab6e50724752 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/IP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/IP.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/IP.o.d" -o ${OBJECTDIR}/_ext/507866066/IP.o ../../Microchip/TCPIP_Stack/IP.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/MODBUSTCPServer.o: ../../Microchip/TCPIP_Stack/MODBUSTCPServer.c  .generated_files/flags/default/e4848f0f07a222ed602b0799d1f88df51b4b7b1c .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/MODBUSTCPServer.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/MODBUSTCPServer.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/MODBUSTCPServer.o.d" -o ${OBJECTDIR}/_ext/507866066/MODBUSTCPServer.o ../../Microchip/TCPIP_Stack/MODBUSTCPServer.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/MPFS2.o: ../../Microchip/TCPIP_Stack/MPFS2.c  .generated_files/flags/default/d2bc214c2b062572baadb30987564d21a504801b .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/MPFS2.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/MPFS2.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/MPFS2.o.d" -o ${OBJECTDIR}/_ext/507866066/MPFS2.o ../../Microchip/TCPIP_Stack/MPFS2.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/NBNS.o: ../../Microchip/TCPIP_Stack/NBNS.c  .generated_files/flags/default/4c7fcf3864f503fc226025e1d4348fe4694e5aa9 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/NBNS.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/NBNS.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/NBNS.o.d" -o ${OBJECTDIR}/_ext/507866066/NBNS.o ../../Microchip/TCPIP_Stack/NBNS.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/RSA.o: ../../Microchip/TCPIP_Stack/RSA.c  .generated_files/flags/default/7417ec473170982bddb60099b91917558636fbdf .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/RSA.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/RSA.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/RSA.o.d" -o ${OBJECTDIR}/_ext/507866066/RSA.o ../../Microchip/TCPIP_Stack/RSA.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/Random.o: ../../Microchip/TCPIP_Stack/Random.c  .generated_files/flags/default/e63d495594dd6dde7c2f9dc0b064d89daa095e42 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/Random.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/Random.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/Random.o.d" -o ${OBJECTDIR}/_ext/507866066/Random.o ../../Microchip/TCPIP_Stack/Random.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/Reboot.o: ../../Microchip/TCPIP_Stack/Reboot.c  .generated_files/flags/default/8ba08e5ca536d253686f920c30d5af8340711cf2 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/Reboot.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/Reboot.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/Reboot.o.d" -o ${OBJECTDIR}/_ext/507866066/Reboot.o ../../Microchip/TCPIP_Stack/Reboot.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/SMTP.o: ../../Microchip/TCPIP_Stack/SMTP.c  .generated_files/flags/default/b1ed4cb7e34079341e85acca2b318021722e0663 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/SMTP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/SMTP.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/SMTP.o.d" -o ${OBJECTDIR}/_ext/507866066/SMTP.o ../../Microchip/TCPIP_Stack/SMTP.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/SNMP.o: ../../Microchip/TCPIP_Stack/SNMP.c  .generated_files/flags/default/f3729b0ea2f1a1fbe7df94b1eb377f4716e00cba .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/SNMP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/SNMP.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/SNMP.o.d" -o ${OBJECTDIR}/_ext/507866066/SNMP.o ../../Microchip/TCPIP_Stack/SNMP.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/SNMPv3.o: ../../Microchip/TCPIP_Stack/SNMPv3.c  .generated_files/flags/default/6e17502fafc529a6503765926b7843f0eeac030d .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/SNMPv3.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/SNMPv3.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/SNMPv3.o.d" -o ${OBJECTDIR}/_ext/507866066/SNMPv3.o ../../Microchip/TCPIP_Stack/SNMPv3.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/SNMPv3USM.o: ../../Microchip/TCPIP_Stack/SNMPv3USM.c  .generated_files/flags/default/f569fd3f98564cb4eef2dc4ec454fae36f81cefc .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/SNMPv3USM.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/SNMPv3USM.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/SNMPv3USM.o.d" -o ${OBJECTDIR}/_ext/507866066/SNMPv3USM.o ../../Microchip/TCPIP_Stack/SNMPv3USM.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/SNTP.o: ../../Microchip/TCPIP_Stack/SNTP.c  .generated_files/flags/default/8f6405d426603cfcb0e2ef8a90841c8ca24e3f7b .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/SNTP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/SNTP.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/SNTP.o.d" -o ${OBJECTDIR}/_ext/507866066/SNTP.o ../../Microchip/TCPIP_Stack/SNTP.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/SPIEEPROM.o: ../../Microchip/TCPIP_Stack/SPIEEPROM.c  .generated_files/flags/default/d4a699cff99c65fe790ca07447424cb954a74113 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/SPIEEPROM.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/SPIEEPROM.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/SPIEEPROM.o.d" -o ${OBJECTDIR}/_ext/507866066/SPIEEPROM.o ../../Microchip/TCPIP_Stack/SPIEEPROM.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/SSL.o: ../../Microchip/TCPIP_Stack/SSL.c  .generated_files/flags/default/79804d15c77c183d5fd9e1d10197d021503ebab9 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/SSL.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/SSL.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/SSL.o.d" -o ${OBJECTDIR}/_ext/507866066/SSL.o ../../Microchip/TCPIP_Stack/SSL.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/StackTsk.o: ../../Microchip/TCPIP_Stack/StackTsk.c  .generated_files/flags/default/99af6c67ff0fa3a5bdef4e30627e05a6e931ea41 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/StackTsk.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/StackTsk.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/StackTsk.o.d" -o ${OBJECTDIR}/_ext/507866066/StackTsk.o ../../Microchip/TCPIP_Stack/StackTsk.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/TCP.o: ../../Microchip/TCPIP_Stack/TCP.c  .generated_files/flags/default/b6d6027fa8a75470b7417b85ac0cb9dffd8c873d .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/TCP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/TCP.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/TCP.o.d" -o ${OBJECTDIR}/_ext/507866066/TCP.o ../../Microchip/TCPIP_Stack/TCP.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/Tick.o: ../../Microchip/TCPIP_Stack/Tick.c  .generated_files/flags/default/a30a01cc26429f7578e33975d00784aeb103b364 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/Tick.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/Tick.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/Tick.o.d" -o ${OBJECTDIR}/_ext/507866066/Tick.o ../../Microchip/TCPIP_Stack/Tick.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/UDP.o: ../../Microchip/TCPIP_Stack/UDP.c  .generated_files/flags/default/ab442d62d2f72b9ae75f0319b700a4f00914b030 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/UDP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/UDP.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/UDP.o.d" -o ${OBJECTDIR}/_ext/507866066/UDP.o ../../Microchip/TCPIP_Stack/UDP.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/dnpv3.o: ../../Microchip/TCPIP_Stack/dnpv3.c  .generated_files/flags/default/91d89e3c2714d9a654513f49f642e7c41aeae402 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/dnpv3.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/dnpv3.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/dnpv3.o.d" -o ${OBJECTDIR}/_ext/507866066/dnpv3.o ../../Microchip/TCPIP_Stack/dnpv3.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/aes.o: ../../wolfssl-3.7.0/wolfcrypt/src/aes.c  .generated_files/flags/default/a7d313c4492a8b29592fa79b3ab7c788283db490 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/aes.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/aes.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/aes.o.d" -o ${OBJECTDIR}/_ext/1236907501/aes.o ../../wolfssl-3.7.0/wolfcrypt/src/aes.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/arc4.o: ../../wolfssl-3.7.0/wolfcrypt/src/arc4.c  .generated_files/flags/default/ec06da5293ace9e1c6daccb111e71ea92ab6f93 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/arc4.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/arc4.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/arc4.o.d" -o ${OBJECTDIR}/_ext/1236907501/arc4.o ../../wolfssl-3.7.0/wolfcrypt/src/arc4.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/asm.o: ../../wolfssl-3.7.0/wolfcrypt/src/asm.c  .generated_files/flags/default/d46462982b52e1b34d1166a08316d3eca58962f9 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/asm.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/asm.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/asm.o.d" -o ${OBJECTDIR}/_ext/1236907501/asm.o ../../wolfssl-3.7.0/wolfcrypt/src/asm.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/asn.o: ../../wolfssl-3.7.0/wolfcrypt/src/asn.c  .generated_files/flags/default/ef065ab44adc035b3582a0925d72e420aefcf7ad .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/asn.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/asn.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/asn.o.d" -o ${OBJECTDIR}/_ext/1236907501/asn.o ../../wolfssl-3.7.0/wolfcrypt/src/asn.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/blake2b.o: ../../wolfssl-3.7.0/wolfcrypt/src/blake2b.c  .generated_files/flags/default/eaa5aaef9fd08c62e6cc5ef40a2f67bd31391859 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/blake2b.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/blake2b.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/blake2b.o.d" -o ${OBJECTDIR}/_ext/1236907501/blake2b.o ../../wolfssl-3.7.0/wolfcrypt/src/blake2b.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/camellia.o: ../../wolfssl-3.7.0/wolfcrypt/src/camellia.c  .generated_files/flags/default/ec9c1e6c1cfe8fd70bbcd7d6f59b81f13ff23464 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/camellia.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/camellia.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/camellia.o.d" -o ${OBJECTDIR}/_ext/1236907501/camellia.o ../../wolfssl-3.7.0/wolfcrypt/src/camellia.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/chacha.o: ../../wolfssl-3.7.0/wolfcrypt/src/chacha.c  .generated_files/flags/default/13b49f260b72f11c5b89af107460afad0d126f79 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/chacha.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/chacha.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/chacha.o.d" -o ${OBJECTDIR}/_ext/1236907501/chacha.o ../../wolfssl-3.7.0/wolfcrypt/src/chacha.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/chacha20_poly1305.o: ../../wolfssl-3.7.0/wolfcrypt/src/chacha20_poly1305.c  .generated_files/flags/default/a50ae2a812a3938ec213c5c2f47304f41db7d5b6 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/chacha20_poly1305.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/chacha20_poly1305.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/chacha20_poly1305.o.d" -o ${OBJECTDIR}/_ext/1236907501/chacha20_poly1305.o ../../wolfssl-3.7.0/wolfcrypt/src/chacha20_poly1305.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/coding.o: ../../wolfssl-3.7.0/wolfcrypt/src/coding.c  .generated_files/flags/default/dd1c57a430d9ed0a447e2a37f793ed2ac2ec3ff1 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/coding.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/coding.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/coding.o.d" -o ${OBJECTDIR}/_ext/1236907501/coding.o ../../wolfssl-3.7.0/wolfcrypt/src/coding.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/compress.o: ../../wolfssl-3.7.0/wolfcrypt/src/compress.c  .generated_files/flags/default/3a00d21ef02a021b35db811227fac62423a7807e .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/compress.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/compress.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/compress.o.d" -o ${OBJECTDIR}/_ext/1236907501/compress.o ../../wolfssl-3.7.0/wolfcrypt/src/compress.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/curve25519.o: ../../wolfssl-3.7.0/wolfcrypt/src/curve25519.c  .generated_files/flags/default/33da6e42dd70b602aa74fc85529e05cef3dcfa21 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/curve25519.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/curve25519.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/curve25519.o.d" -o ${OBJECTDIR}/_ext/1236907501/curve25519.o ../../wolfssl-3.7.0/wolfcrypt/src/curve25519.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/des3.o: ../../wolfssl-3.7.0/wolfcrypt/src/des3.c  .generated_files/flags/default/464a3b4d070c69e28a96edbd52492eeb48cc6371 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/des3.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/des3.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/des3.o.d" -o ${OBJECTDIR}/_ext/1236907501/des3.o ../../wolfssl-3.7.0/wolfcrypt/src/des3.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/dh.o: ../../wolfssl-3.7.0/wolfcrypt/src/dh.c  .generated_files/flags/default/30bc8eddb9313da87eecee3e20fa670d0c6efba2 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/dh.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/dh.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/dh.o.d" -o ${OBJECTDIR}/_ext/1236907501/dh.o ../../wolfssl-3.7.0/wolfcrypt/src/dh.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/dsa.o: ../../wolfssl-3.7.0/wolfcrypt/src/dsa.c  .generated_files/flags/default/d526795dcb2013fd81350599d05497071af7088 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/dsa.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/dsa.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/dsa.o.d" -o ${OBJECTDIR}/_ext/1236907501/dsa.o ../../wolfssl-3.7.0/wolfcrypt/src/dsa.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/ecc.o: ../../wolfssl-3.7.0/wolfcrypt/src/ecc.c  .generated_files/flags/default/1d827708bf5bd47d8c10d945599043c215a9f958 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ecc.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ecc.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/ecc.o.d" -o ${OBJECTDIR}/_ext/1236907501/ecc.o ../../wolfssl-3.7.0/wolfcrypt/src/ecc.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/ecc_fp.o: ../../wolfssl-3.7.0/wolfcrypt/src/ecc_fp.c  .generated_files/flags/default/7770174c1a2355b652500fa2743b761e931ed8b7 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ecc_fp.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ecc_fp.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/ecc_fp.o.d" -o ${OBJECTDIR}/_ext/1236907501/ecc_fp.o ../../wolfssl-3.7.0/wolfcrypt/src/ecc_fp.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/ed25519.o: ../../wolfssl-3.7.0/wolfcrypt/src/ed25519.c  .generated_files/flags/default/e4b3f3d99f108a428ba91275570a25e96b187068 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ed25519.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ed25519.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/ed25519.o.d" -o ${OBJECTDIR}/_ext/1236907501/ed25519.o ../../wolfssl-3.7.0/wolfcrypt/src/ed25519.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/error.o: ../../wolfssl-3.7.0/wolfcrypt/src/error.c  .generated_files/flags/default/3f01a157335db7e057f9c3129e894a5d7df45299 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/error.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/error.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/error.o.d" -o ${OBJECTDIR}/_ext/1236907501/error.o ../../wolfssl-3.7.0/wolfcrypt/src/error.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/fe_low_mem.o: ../../wolfssl-3.7.0/wolfcrypt/src/fe_low_mem.c  .generated_files/flags/default/3c096bcad2ac608a38227079951423ecc5ba8399 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/fe_low_mem.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/fe_low_mem.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/fe_low_mem.o.d" -o ${OBJECTDIR}/_ext/1236907501/fe_low_mem.o ../../wolfssl-3.7.0/wolfcrypt/src/fe_low_mem.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/fe_operations.o: ../../wolfssl-3.7.0/wolfcrypt/src/fe_operations.c  .generated_files/flags/default/9914d91479acdbba458c43aa9a6d5bd91abcae2d .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/fe_operations.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/fe_operations.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/fe_operations.o.d" -o ${OBJECTDIR}/_ext/1236907501/fe_operations.o ../../wolfssl-3.7.0/wolfcrypt/src/fe_operations.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/ge_low_mem.o: ../../wolfssl-3.7.0/wolfcrypt/src/ge_low_mem.c  .generated_files/flags/default/c6d5bad2c82dea7764dcee32b9af8ea0f9f13367 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ge_low_mem.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ge_low_mem.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/ge_low_mem.o.d" -o ${OBJECTDIR}/_ext/1236907501/ge_low_mem.o ../../wolfssl-3.7.0/wolfcrypt/src/ge_low_mem.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/ge_operations.o: ../../wolfssl-3.7.0/wolfcrypt/src/ge_operations.c  .generated_files/flags/default/2c52819dc489670e1a919f7c9098b965cec8fe19 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ge_operations.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ge_operations.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/ge_operations.o.d" -o ${OBJECTDIR}/_ext/1236907501/ge_operations.o ../../wolfssl-3.7.0/wolfcrypt/src/ge_operations.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/hash.o: ../../wolfssl-3.7.0/wolfcrypt/src/hash.c  .generated_files/flags/default/56308db25d6cc8f8ef1edc0eb9f62d2a935d500e .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/hash.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/hash.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/hash.o.d" -o ${OBJECTDIR}/_ext/1236907501/hash.o ../../wolfssl-3.7.0/wolfcrypt/src/hash.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/hc128.o: ../../wolfssl-3.7.0/wolfcrypt/src/hc128.c  .generated_files/flags/default/97753fe55aff8632dc9201db2de37562af1254ee .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/hc128.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/hc128.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/hc128.o.d" -o ${OBJECTDIR}/_ext/1236907501/hc128.o ../../wolfssl-3.7.0/wolfcrypt/src/hc128.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/hmac.o: ../../wolfssl-3.7.0/wolfcrypt/src/hmac.c  .generated_files/flags/default/89811853d2460a8bdd2ae1d44fa97a6215e80c78 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/hmac.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/hmac.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/hmac.o.d" -o ${OBJECTDIR}/_ext/1236907501/hmac.o ../../wolfssl-3.7.0/wolfcrypt/src/hmac.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/idea.o: ../../wolfssl-3.7.0/wolfcrypt/src/idea.c  .generated_files/flags/default/915eb7ddb6e91070423a066f466826c963fd6c98 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/idea.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/idea.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/idea.o.d" -o ${OBJECTDIR}/_ext/1236907501/idea.o ../../wolfssl-3.7.0/wolfcrypt/src/idea.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/integer.o: ../../wolfssl-3.7.0/wolfcrypt/src/integer.c  .generated_files/flags/default/3df3b3aa40c31aa12c75d103c1d7b11fcb9cc618 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/integer.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/integer.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/integer.o.d" -o ${OBJECTDIR}/_ext/1236907501/integer.o ../../wolfssl-3.7.0/wolfcrypt/src/integer.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/logging.o: ../../wolfssl-3.7.0/wolfcrypt/src/logging.c  .generated_files/flags/default/c7036e3ece435fb4614781f19e8a62f95b0f3961 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/logging.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/logging.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/logging.o.d" -o ${OBJECTDIR}/_ext/1236907501/logging.o ../../wolfssl-3.7.0/wolfcrypt/src/logging.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/md2.o: ../../wolfssl-3.7.0/wolfcrypt/src/md2.c  .generated_files/flags/default/3f23fda86d203b6b536909a3df7b2872d05f4bfa .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/md2.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/md2.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/md2.o.d" -o ${OBJECTDIR}/_ext/1236907501/md2.o ../../wolfssl-3.7.0/wolfcrypt/src/md2.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/md4.o: ../../wolfssl-3.7.0/wolfcrypt/src/md4.c  .generated_files/flags/default/5535773f96d45f8951a60d1fe28b1b9820d9188d .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/md4.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/md4.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/md4.o.d" -o ${OBJECTDIR}/_ext/1236907501/md4.o ../../wolfssl-3.7.0/wolfcrypt/src/md4.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/md5.o: ../../wolfssl-3.7.0/wolfcrypt/src/md5.c  .generated_files/flags/default/2b84534f49534f4fc17f32461ad8662c2a512897 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/md5.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/md5.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/md5.o.d" -o ${OBJECTDIR}/_ext/1236907501/md5.o ../../wolfssl-3.7.0/wolfcrypt/src/md5.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/memory.o: ../../wolfssl-3.7.0/wolfcrypt/src/memory.c  .generated_files/flags/default/a21e4bb9ce38eb45c94d6212bca46815cf5b1a22 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/memory.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/memory.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/memory.o.d" -o ${OBJECTDIR}/_ext/1236907501/memory.o ../../wolfssl-3.7.0/wolfcrypt/src/memory.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/misc.o: ../../wolfssl-3.7.0/wolfcrypt/src/misc.c  .generated_files/flags/default/cae2308dfcf4f05b6ad8a76dccb935f39643eaa8 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/misc.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/misc.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/misc.o.d" -o ${OBJECTDIR}/_ext/1236907501/misc.o ../../wolfssl-3.7.0/wolfcrypt/src/misc.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/pkcs7.o: ../../wolfssl-3.7.0/wolfcrypt/src/pkcs7.c  .generated_files/flags/default/97efaa4a888842e09a0cca440c77a6cdb9ef2bdf .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/pkcs7.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/pkcs7.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/pkcs7.o.d" -o ${OBJECTDIR}/_ext/1236907501/pkcs7.o ../../wolfssl-3.7.0/wolfcrypt/src/pkcs7.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/poly1305.o: ../../wolfssl-3.7.0/wolfcrypt/src/poly1305.c  .generated_files/flags/default/c4c043d42b98a8e50b8892463ef0d6f9d4ee7dfb .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/poly1305.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/poly1305.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/poly1305.o.d" -o ${OBJECTDIR}/_ext/1236907501/poly1305.o ../../wolfssl-3.7.0/wolfcrypt/src/poly1305.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/pwdbased.o: ../../wolfssl-3.7.0/wolfcrypt/src/pwdbased.c  .generated_files/flags/default/d0ad795670952a58bc2d966add6ede1a91568e14 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/pwdbased.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/pwdbased.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/pwdbased.o.d" -o ${OBJECTDIR}/_ext/1236907501/pwdbased.o ../../wolfssl-3.7.0/wolfcrypt/src/pwdbased.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/rabbit.o: ../../wolfssl-3.7.0/wolfcrypt/src/rabbit.c  .generated_files/flags/default/2b9778f52cd75104b42bb32a58e89ec4e99a084d .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/rabbit.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/rabbit.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/rabbit.o.d" -o ${OBJECTDIR}/_ext/1236907501/rabbit.o ../../wolfssl-3.7.0/wolfcrypt/src/rabbit.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/ripemd.o: ../../wolfssl-3.7.0/wolfcrypt/src/ripemd.c  .generated_files/flags/default/a875fb96983b1ab7c71fa3e8507539aeb67804ff .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ripemd.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ripemd.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/ripemd.o.d" -o ${OBJECTDIR}/_ext/1236907501/ripemd.o ../../wolfssl-3.7.0/wolfcrypt/src/ripemd.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/sha.o: ../../wolfssl-3.7.0/wolfcrypt/src/sha.c  .generated_files/flags/default/42824ed78547f0292c168207d3d2f84c1fcf7b91 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/sha.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/sha.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/sha.o.d" -o ${OBJECTDIR}/_ext/1236907501/sha.o ../../wolfssl-3.7.0/wolfcrypt/src/sha.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/sha256.o: ../../wolfssl-3.7.0/wolfcrypt/src/sha256.c  .generated_files/flags/default/cee7cdd92190ff29caeb365f94751fd0a93abaa3 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/sha256.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/sha256.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/sha256.o.d" -o ${OBJECTDIR}/_ext/1236907501/sha256.o ../../wolfssl-3.7.0/wolfcrypt/src/sha256.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/sha512.o: ../../wolfssl-3.7.0/wolfcrypt/src/sha512.c  .generated_files/flags/default/378b07cea847cc2aa5208c4d6b4a28fcb9da249 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/sha512.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/sha512.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/sha512.o.d" -o ${OBJECTDIR}/_ext/1236907501/sha512.o ../../wolfssl-3.7.0/wolfcrypt/src/sha512.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/srp.o: ../../wolfssl-3.7.0/wolfcrypt/src/srp.c  .generated_files/flags/default/2522c4aba9001b30d01792cfed6040ada247f406 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/srp.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/srp.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/srp.o.d" -o ${OBJECTDIR}/_ext/1236907501/srp.o ../../wolfssl-3.7.0/wolfcrypt/src/srp.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/tfm.o: ../../wolfssl-3.7.0/wolfcrypt/src/tfm.c  .generated_files/flags/default/e0fe0ba546b2ab7f96db75cc5a879fe52639e83a .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/tfm.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/tfm.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/tfm.o.d" -o ${OBJECTDIR}/_ext/1236907501/tfm.o ../../wolfssl-3.7.0/wolfcrypt/src/tfm.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/w_random.o: ../../wolfssl-3.7.0/wolfcrypt/src/w_random.c  .generated_files/flags/default/f7f95b63b5ffdf5b705eb74ce7f942e6e3cb3a15 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/w_random.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/w_random.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/w_random.o.d" -o ${OBJECTDIR}/_ext/1236907501/w_random.o ../../wolfssl-3.7.0/wolfcrypt/src/w_random.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/w_rsa.o: ../../wolfssl-3.7.0/wolfcrypt/src/w_rsa.c  .generated_files/flags/default/7e27326a1047d1a623c226b131d3db27dedbb523 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/w_rsa.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/w_rsa.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/w_rsa.o.d" -o ${OBJECTDIR}/_ext/1236907501/w_rsa.o ../../wolfssl-3.7.0/wolfcrypt/src/w_rsa.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/wc_encrypt.o: ../../wolfssl-3.7.0/wolfcrypt/src/wc_encrypt.c  .generated_files/flags/default/47ad74216827ea630256240031d00f4661fb883d .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/wc_encrypt.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/wc_encrypt.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/wc_encrypt.o.d" -o ${OBJECTDIR}/_ext/1236907501/wc_encrypt.o ../../wolfssl-3.7.0/wolfcrypt/src/wc_encrypt.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/wc_port.o: ../../wolfssl-3.7.0/wolfcrypt/src/wc_port.c  .generated_files/flags/default/d7e3d8238f19cefde28bf1b6efa9c5c3fd82e2f7 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/wc_port.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/wc_port.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/wc_port.o.d" -o ${OBJECTDIR}/_ext/1236907501/wc_port.o ../../wolfssl-3.7.0/wolfcrypt/src/wc_port.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/310630624/crl.o: ../../wolfssl-3.7.0/src/crl.c  .generated_files/flags/default/acc446aa67f265e6f4d6fae322c18394aece8cd0 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/310630624" 
	@${RM} ${OBJECTDIR}/_ext/310630624/crl.o.d 
	@${RM} ${OBJECTDIR}/_ext/310630624/crl.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/310630624/crl.o.d" -o ${OBJECTDIR}/_ext/310630624/crl.o ../../wolfssl-3.7.0/src/crl.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/310630624/internal.o: ../../wolfssl-3.7.0/src/internal.c  .generated_files/flags/default/10bf346fab864b298b399720f7b9b92e9d7f7bba .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/310630624" 
	@${RM} ${OBJECTDIR}/_ext/310630624/internal.o.d 
	@${RM} ${OBJECTDIR}/_ext/310630624/internal.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/310630624/internal.o.d" -o ${OBJECTDIR}/_ext/310630624/internal.o ../../wolfssl-3.7.0/src/internal.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/310630624/io.o: ../../wolfssl-3.7.0/src/io.c  .generated_files/flags/default/630d6bc60daede23e3c846879929dea31e4e91c6 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/310630624" 
	@${RM} ${OBJECTDIR}/_ext/310630624/io.o.d 
	@${RM} ${OBJECTDIR}/_ext/310630624/io.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/310630624/io.o.d" -o ${OBJECTDIR}/_ext/310630624/io.o ../../wolfssl-3.7.0/src/io.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/310630624/keys.o: ../../wolfssl-3.7.0/src/keys.c  .generated_files/flags/default/726d187fc88fd7d57f473428837929438c80a333 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/310630624" 
	@${RM} ${OBJECTDIR}/_ext/310630624/keys.o.d 
	@${RM} ${OBJECTDIR}/_ext/310630624/keys.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/310630624/keys.o.d" -o ${OBJECTDIR}/_ext/310630624/keys.o ../../wolfssl-3.7.0/src/keys.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/310630624/ocsp.o: ../../wolfssl-3.7.0/src/ocsp.c  .generated_files/flags/default/b2e22ec637ef9fad4ab01157a0235fe8b0832808 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/310630624" 
	@${RM} ${OBJECTDIR}/_ext/310630624/ocsp.o.d 
	@${RM} ${OBJECTDIR}/_ext/310630624/ocsp.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/310630624/ocsp.o.d" -o ${OBJECTDIR}/_ext/310630624/ocsp.o ../../wolfssl-3.7.0/src/ocsp.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/310630624/tls.o: ../../wolfssl-3.7.0/src/tls.c  .generated_files/flags/default/b2e8b4e0db891db204d443dbf359d69785818232 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/310630624" 
	@${RM} ${OBJECTDIR}/_ext/310630624/tls.o.d 
	@${RM} ${OBJECTDIR}/_ext/310630624/tls.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/310630624/tls.o.d" -o ${OBJECTDIR}/_ext/310630624/tls.o ../../wolfssl-3.7.0/src/tls.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/310630624/w_ssl.o: ../../wolfssl-3.7.0/src/w_ssl.c  .generated_files/flags/default/8f989ddce09be9dd0a42b966626c2b74ae806328 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/310630624" 
	@${RM} ${OBJECTDIR}/_ext/310630624/w_ssl.o.d 
	@${RM} ${OBJECTDIR}/_ext/310630624/w_ssl.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/310630624/w_ssl.o.d" -o ${OBJECTDIR}/_ext/310630624/w_ssl.o ../../wolfssl-3.7.0/src/w_ssl.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1472/CustomHTTPApp.o: ../CustomHTTPApp.c  .generated_files/flags/default/d7b5314c28db64dffb7b8b97973deb06d8eee18 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1472" 
	@${RM} ${OBJECTDIR}/_ext/1472/CustomHTTPApp.o.d 
	@${RM} ${OBJECTDIR}/_ext/1472/CustomHTTPApp.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O2 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1472/CustomHTTPApp.o.d" -o ${OBJECTDIR}/_ext/1472/CustomHTTPApp.o ../CustomHTTPApp.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1472/CustomSNMPApp.o: ../CustomSNMPApp.c  .generated_files/flags/default/d3ce1df4afa7f8953e32237d9bc99d55b832bdc .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1472" 
	@${RM} ${OBJECTDIR}/_ext/1472/CustomSNMPApp.o.d 
	@${RM} ${OBJECTDIR}/_ext/1472/CustomSNMPApp.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O2 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1472/CustomSNMPApp.o.d" -o ${OBJECTDIR}/_ext/1472/CustomSNMPApp.o ../CustomSNMPApp.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1472/Main.o: ../Main.c  .generated_files/flags/default/4d4c512801dcb426c75bf1416b03ed78f693f8c1 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1472" 
	@${RM} ${OBJECTDIR}/_ext/1472/Main.o.d 
	@${RM} ${OBJECTDIR}/_ext/1472/Main.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1472/Main.o.d" -o ${OBJECTDIR}/_ext/1472/Main.o ../Main.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1472/SMTPApp.o: ../SMTPApp.c  .generated_files/flags/default/67e47ffd25292db25f81174eaba86b3ca448a81a .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1472" 
	@${RM} ${OBJECTDIR}/_ext/1472/SMTPApp.o.d 
	@${RM} ${OBJECTDIR}/_ext/1472/SMTPApp.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1472/SMTPApp.o.d" -o ${OBJECTDIR}/_ext/1472/SMTPApp.o ../SMTPApp.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1472/CustomSSLCert.o: ../CustomSSLCert.c  .generated_files/flags/default/16335d3a412be13660259432f7d07735c4756242 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1472" 
	@${RM} ${OBJECTDIR}/_ext/1472/CustomSSLCert.o.d 
	@${RM} ${OBJECTDIR}/_ext/1472/CustomSSLCert.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1472/CustomSSLCert.o.d" -o ${OBJECTDIR}/_ext/1472/CustomSSLCert.o ../CustomSSLCert.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1472/GenericTCPServer.o: ../GenericTCPServer.c  .generated_files/flags/default/2719edb6ab31097a39e8da1a3eed44c34db270c0 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1472" 
	@${RM} ${OBJECTDIR}/_ext/1472/GenericTCPServer.o.d 
	@${RM} ${OBJECTDIR}/_ext/1472/GenericTCPServer.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1472/GenericTCPServer.o.d" -o ${OBJECTDIR}/_ext/1472/GenericTCPServer.o ../GenericTCPServer.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1472/UDPMulticastServer.o: ../UDPMulticastServer.c  .generated_files/flags/default/d4e56e7eb51e96cc17f863b4f7da69624f6b8b9e .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1472" 
	@${RM} ${OBJECTDIR}/_ext/1472/UDPMulticastServer.o.d 
	@${RM} ${OBJECTDIR}/_ext/1472/UDPMulticastServer.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1472/UDPMulticastServer.o.d" -o ${OBJECTDIR}/_ext/1472/UDPMulticastServer.o ../UDPMulticastServer.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1472/BerkeleyTCPClient.o: ../BerkeleyTCPClient.c  .generated_files/flags/default/77177585cfe2022019ba60649acb7f0b47e00489 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1472" 
	@${RM} ${OBJECTDIR}/_ext/1472/BerkeleyTCPClient.o.d 
	@${RM} ${OBJECTDIR}/_ext/1472/BerkeleyTCPClient.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1472/BerkeleyTCPClient.o.d" -o ${OBJECTDIR}/_ext/1472/BerkeleyTCPClient.o ../BerkeleyTCPClient.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1472/UDPMulticastClient.o: ../UDPMulticastClient.c  .generated_files/flags/default/1e957d5c631ca37cfa3509b675640249776432e0 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1472" 
	@${RM} ${OBJECTDIR}/_ext/1472/UDPMulticastClient.o.d 
	@${RM} ${OBJECTDIR}/_ext/1472/UDPMulticastClient.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG   -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1472/UDPMulticastClient.o.d" -o ${OBJECTDIR}/_ext/1472/UDPMulticastClient.o ../UDPMulticastClient.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
else
${OBJECTDIR}/_ext/507866066/ARCFOUR.o: ../../Microchip/TCPIP_Stack/ARCFOUR.c  .generated_files/flags/default/b8d3f961fecc87c2b31062f9deb404bd831ff209 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/ARCFOUR.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/ARCFOUR.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/ARCFOUR.o.d" -o ${OBJECTDIR}/_ext/507866066/ARCFOUR.o ../../Microchip/TCPIP_Stack/ARCFOUR.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/ARP.o: ../../Microchip/TCPIP_Stack/ARP.c  .generated_files/flags/default/563241e7fbd18654cdb21767a16575156d0d67b6 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/ARP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/ARP.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/ARP.o.d" -o ${OBJECTDIR}/_ext/507866066/ARP.o ../../Microchip/TCPIP_Stack/ARP.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/Announce.o: ../../Microchip/TCPIP_Stack/Announce.c  .generated_files/flags/default/7c48d2cd06c542cbc955dba9de78b60c9a156df .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/Announce.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/Announce.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/Announce.o.d" -o ${OBJECTDIR}/_ext/507866066/Announce.o ../../Microchip/TCPIP_Stack/Announce.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/AutoIP.o: ../../Microchip/TCPIP_Stack/AutoIP.c  .generated_files/flags/default/a2ff6e4f6164e386cc138f4566b58925fa083063 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/AutoIP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/AutoIP.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/AutoIP.o.d" -o ${OBJECTDIR}/_ext/507866066/AutoIP.o ../../Microchip/TCPIP_Stack/AutoIP.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/BerkeleyAPI.o: ../../Microchip/TCPIP_Stack/BerkeleyAPI.c  .generated_files/flags/default/5968cd21af3a3e7bee45c8d9320f11ec1745c0b8 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/BerkeleyAPI.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/BerkeleyAPI.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/BerkeleyAPI.o.d" -o ${OBJECTDIR}/_ext/507866066/BerkeleyAPI.o ../../Microchip/TCPIP_Stack/BerkeleyAPI.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/BigInt.o: ../../Microchip/TCPIP_Stack/BigInt.c  .generated_files/flags/default/e9d08929cbf4993bbeca9349f7c7de36549974ff .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/BigInt.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/BigInt.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/BigInt.o.d" -o ${OBJECTDIR}/_ext/507866066/BigInt.o ../../Microchip/TCPIP_Stack/BigInt.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/DHCP.o: ../../Microchip/TCPIP_Stack/DHCP.c  .generated_files/flags/default/8fec1da4143eda542eda001f8794fbdaa44e0486 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/DHCP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/DHCP.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/DHCP.o.d" -o ${OBJECTDIR}/_ext/507866066/DHCP.o ../../Microchip/TCPIP_Stack/DHCP.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/DHCPs.o: ../../Microchip/TCPIP_Stack/DHCPs.c  .generated_files/flags/default/1f14f4be790662f01e64e36bb62a8788300a2861 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/DHCPs.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/DHCPs.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/DHCPs.o.d" -o ${OBJECTDIR}/_ext/507866066/DHCPs.o ../../Microchip/TCPIP_Stack/DHCPs.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/DNS.o: ../../Microchip/TCPIP_Stack/DNS.c  .generated_files/flags/default/341d5108a555fda169299376ddeffc2a7762338e .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/DNS.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/DNS.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/DNS.o.d" -o ${OBJECTDIR}/_ext/507866066/DNS.o ../../Microchip/TCPIP_Stack/DNS.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/DNSs.o: ../../Microchip/TCPIP_Stack/DNSs.c  .generated_files/flags/default/5520376c07bc4b93398186368957722ccc5c1197 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/DNSs.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/DNSs.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/DNSs.o.d" -o ${OBJECTDIR}/_ext/507866066/DNSs.o ../../Microchip/TCPIP_Stack/DNSs.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/Delay.o: ../../Microchip/TCPIP_Stack/Delay.c  .generated_files/flags/default/d702cab571b24a5181f8d6ccc25a0401d8696fa0 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/Delay.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/Delay.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/Delay.o.d" -o ${OBJECTDIR}/_ext/507866066/Delay.o ../../Microchip/TCPIP_Stack/Delay.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/DynDNS.o: ../../Microchip/TCPIP_Stack/DynDNS.c  .generated_files/flags/default/47be529edd6268ea366a3dbca7ab3dd36e7bd0ef .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/DynDNS.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/DynDNS.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/DynDNS.o.d" -o ${OBJECTDIR}/_ext/507866066/DynDNS.o ../../Microchip/TCPIP_Stack/DynDNS.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/ENCX24J600.o: ../../Microchip/TCPIP_Stack/ENCX24J600.c  .generated_files/flags/default/696d5b0a414c3d1c807a7c6d55c80b05093850ca .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/ENCX24J600.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/ENCX24J600.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/ENCX24J600.o.d" -o ${OBJECTDIR}/_ext/507866066/ENCX24J600.o ../../Microchip/TCPIP_Stack/ENCX24J600.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/FileSystem.o: ../../Microchip/TCPIP_Stack/FileSystem.c  .generated_files/flags/default/de49b3376e1efa17c7e11cc4cefda524992bdd36 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/FileSystem.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/FileSystem.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/FileSystem.o.d" -o ${OBJECTDIR}/_ext/507866066/FileSystem.o ../../Microchip/TCPIP_Stack/FileSystem.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/HTTP2.o: ../../Microchip/TCPIP_Stack/HTTP2.c  .generated_files/flags/default/5d177f1e03b87c291d624d3a38b62e1bd2662999 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/HTTP2.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/HTTP2.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/HTTP2.o.d" -o ${OBJECTDIR}/_ext/507866066/HTTP2.o ../../Microchip/TCPIP_Stack/HTTP2.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/Hashes.o: ../../Microchip/TCPIP_Stack/Hashes.c  .generated_files/flags/default/775dff6bfba7a4ab028959cd34785b9888498f41 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/Hashes.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/Hashes.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/Hashes.o.d" -o ${OBJECTDIR}/_ext/507866066/Hashes.o ../../Microchip/TCPIP_Stack/Hashes.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/Helpers.o: ../../Microchip/TCPIP_Stack/Helpers.c  .generated_files/flags/default/6b3565603112141a99c9e8055dca270fc4852e13 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/Helpers.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/Helpers.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/Helpers.o.d" -o ${OBJECTDIR}/_ext/507866066/Helpers.o ../../Microchip/TCPIP_Stack/Helpers.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/ICMP.o: ../../Microchip/TCPIP_Stack/ICMP.c  .generated_files/flags/default/8b027f7a31a48b0d851f22d3fffef009703437d5 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/ICMP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/ICMP.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/ICMP.o.d" -o ${OBJECTDIR}/_ext/507866066/ICMP.o ../../Microchip/TCPIP_Stack/ICMP.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/IGMPV2.o: ../../Microchip/TCPIP_Stack/IGMPV2.c  .generated_files/flags/default/b4897e7d931afc4d7ffd7f1118ad7c6ce01e78de .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/IGMPV2.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/IGMPV2.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/IGMPV2.o.d" -o ${OBJECTDIR}/_ext/507866066/IGMPV2.o ../../Microchip/TCPIP_Stack/IGMPV2.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/IP.o: ../../Microchip/TCPIP_Stack/IP.c  .generated_files/flags/default/a26e8c2c79d400c83289856a317809c431e76bc6 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/IP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/IP.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/IP.o.d" -o ${OBJECTDIR}/_ext/507866066/IP.o ../../Microchip/TCPIP_Stack/IP.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/MODBUSTCPServer.o: ../../Microchip/TCPIP_Stack/MODBUSTCPServer.c  .generated_files/flags/default/c68c28d8d4bccdb72716e5475c6cd3bc9d9b42cb .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/MODBUSTCPServer.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/MODBUSTCPServer.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/MODBUSTCPServer.o.d" -o ${OBJECTDIR}/_ext/507866066/MODBUSTCPServer.o ../../Microchip/TCPIP_Stack/MODBUSTCPServer.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/MPFS2.o: ../../Microchip/TCPIP_Stack/MPFS2.c  .generated_files/flags/default/89c1ce44c11b4e1fb418a2df13cf342b2b1fe739 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/MPFS2.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/MPFS2.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/MPFS2.o.d" -o ${OBJECTDIR}/_ext/507866066/MPFS2.o ../../Microchip/TCPIP_Stack/MPFS2.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/NBNS.o: ../../Microchip/TCPIP_Stack/NBNS.c  .generated_files/flags/default/828a2a0d26020d5560d76d0853c3cb90b3b4ee65 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/NBNS.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/NBNS.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/NBNS.o.d" -o ${OBJECTDIR}/_ext/507866066/NBNS.o ../../Microchip/TCPIP_Stack/NBNS.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/RSA.o: ../../Microchip/TCPIP_Stack/RSA.c  .generated_files/flags/default/dbda3d7d419b543b1a582aa3456c1b1b020bc802 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/RSA.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/RSA.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/RSA.o.d" -o ${OBJECTDIR}/_ext/507866066/RSA.o ../../Microchip/TCPIP_Stack/RSA.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/Random.o: ../../Microchip/TCPIP_Stack/Random.c  .generated_files/flags/default/e4b047edecaa40eb155ea4d6235c019b99591d9a .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/Random.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/Random.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/Random.o.d" -o ${OBJECTDIR}/_ext/507866066/Random.o ../../Microchip/TCPIP_Stack/Random.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/Reboot.o: ../../Microchip/TCPIP_Stack/Reboot.c  .generated_files/flags/default/837b31d62542ddd4ef4f98e4f301d7da7a81dd87 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/Reboot.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/Reboot.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/Reboot.o.d" -o ${OBJECTDIR}/_ext/507866066/Reboot.o ../../Microchip/TCPIP_Stack/Reboot.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/SMTP.o: ../../Microchip/TCPIP_Stack/SMTP.c  .generated_files/flags/default/ebe50d01eb20c0cfc0fca0f8034db6d11a63bd99 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/SMTP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/SMTP.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/SMTP.o.d" -o ${OBJECTDIR}/_ext/507866066/SMTP.o ../../Microchip/TCPIP_Stack/SMTP.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/SNMP.o: ../../Microchip/TCPIP_Stack/SNMP.c  .generated_files/flags/default/a5d7fdcfb83f2fb6d5e6a3e05f75c135586da73c .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/SNMP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/SNMP.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/SNMP.o.d" -o ${OBJECTDIR}/_ext/507866066/SNMP.o ../../Microchip/TCPIP_Stack/SNMP.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/SNMPv3.o: ../../Microchip/TCPIP_Stack/SNMPv3.c  .generated_files/flags/default/118d11cbd66de4178cab767ae7d5e3ad091de74a .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/SNMPv3.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/SNMPv3.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/SNMPv3.o.d" -o ${OBJECTDIR}/_ext/507866066/SNMPv3.o ../../Microchip/TCPIP_Stack/SNMPv3.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/SNMPv3USM.o: ../../Microchip/TCPIP_Stack/SNMPv3USM.c  .generated_files/flags/default/f70e0b2da91279eac8a219f144ef1016e61e00c9 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/SNMPv3USM.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/SNMPv3USM.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/SNMPv3USM.o.d" -o ${OBJECTDIR}/_ext/507866066/SNMPv3USM.o ../../Microchip/TCPIP_Stack/SNMPv3USM.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/SNTP.o: ../../Microchip/TCPIP_Stack/SNTP.c  .generated_files/flags/default/c76bd2d49b8dd3ac76fbabe9b14f9245db82760d .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/SNTP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/SNTP.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/SNTP.o.d" -o ${OBJECTDIR}/_ext/507866066/SNTP.o ../../Microchip/TCPIP_Stack/SNTP.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/SPIEEPROM.o: ../../Microchip/TCPIP_Stack/SPIEEPROM.c  .generated_files/flags/default/9e4995957168174c2ab9b0b0a87f99d1eeefe066 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/SPIEEPROM.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/SPIEEPROM.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/SPIEEPROM.o.d" -o ${OBJECTDIR}/_ext/507866066/SPIEEPROM.o ../../Microchip/TCPIP_Stack/SPIEEPROM.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/SSL.o: ../../Microchip/TCPIP_Stack/SSL.c  .generated_files/flags/default/3425d422a1e24affb6e2f6bdb1d565fe10361ce5 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/SSL.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/SSL.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/SSL.o.d" -o ${OBJECTDIR}/_ext/507866066/SSL.o ../../Microchip/TCPIP_Stack/SSL.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/StackTsk.o: ../../Microchip/TCPIP_Stack/StackTsk.c  .generated_files/flags/default/562d5245f46607b43684d25ac3bd52e5b09702ee .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/StackTsk.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/StackTsk.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/StackTsk.o.d" -o ${OBJECTDIR}/_ext/507866066/StackTsk.o ../../Microchip/TCPIP_Stack/StackTsk.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/TCP.o: ../../Microchip/TCPIP_Stack/TCP.c  .generated_files/flags/default/e28f62a034a0182dbe98d1da89fe1f0059c9555d .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/TCP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/TCP.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/TCP.o.d" -o ${OBJECTDIR}/_ext/507866066/TCP.o ../../Microchip/TCPIP_Stack/TCP.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/Tick.o: ../../Microchip/TCPIP_Stack/Tick.c  .generated_files/flags/default/6a2137f9f8870c82366d5fb361db6bfbffb0277e .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/Tick.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/Tick.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/Tick.o.d" -o ${OBJECTDIR}/_ext/507866066/Tick.o ../../Microchip/TCPIP_Stack/Tick.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/UDP.o: ../../Microchip/TCPIP_Stack/UDP.c  .generated_files/flags/default/4d9ad735e5899c06cad3b1eec17b36ada0a395e0 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/UDP.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/UDP.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/UDP.o.d" -o ${OBJECTDIR}/_ext/507866066/UDP.o ../../Microchip/TCPIP_Stack/UDP.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/507866066/dnpv3.o: ../../Microchip/TCPIP_Stack/dnpv3.c  .generated_files/flags/default/48adf61f1bb2e7b4c49c61d92ffb8737042f820b .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/507866066" 
	@${RM} ${OBJECTDIR}/_ext/507866066/dnpv3.o.d 
	@${RM} ${OBJECTDIR}/_ext/507866066/dnpv3.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/507866066/dnpv3.o.d" -o ${OBJECTDIR}/_ext/507866066/dnpv3.o ../../Microchip/TCPIP_Stack/dnpv3.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/aes.o: ../../wolfssl-3.7.0/wolfcrypt/src/aes.c  .generated_files/flags/default/e5dcfca26edc4f0af1ff7610ca97117394f20fc8 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/aes.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/aes.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/aes.o.d" -o ${OBJECTDIR}/_ext/1236907501/aes.o ../../wolfssl-3.7.0/wolfcrypt/src/aes.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/arc4.o: ../../wolfssl-3.7.0/wolfcrypt/src/arc4.c  .generated_files/flags/default/3524a1e3f0b5f23d16819cfd30a4d15cd6400880 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/arc4.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/arc4.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/arc4.o.d" -o ${OBJECTDIR}/_ext/1236907501/arc4.o ../../wolfssl-3.7.0/wolfcrypt/src/arc4.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/asm.o: ../../wolfssl-3.7.0/wolfcrypt/src/asm.c  .generated_files/flags/default/8fb7efcd148a1338eadb55fcf346aa3fafcf7a35 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/asm.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/asm.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/asm.o.d" -o ${OBJECTDIR}/_ext/1236907501/asm.o ../../wolfssl-3.7.0/wolfcrypt/src/asm.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/asn.o: ../../wolfssl-3.7.0/wolfcrypt/src/asn.c  .generated_files/flags/default/a8c205cbb006b50030b1cb8f85c6f9f001a9ca14 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/asn.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/asn.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/asn.o.d" -o ${OBJECTDIR}/_ext/1236907501/asn.o ../../wolfssl-3.7.0/wolfcrypt/src/asn.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/blake2b.o: ../../wolfssl-3.7.0/wolfcrypt/src/blake2b.c  .generated_files/flags/default/85f11d6a1994ad82b9ca3a5910aa4f038840ee1c .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/blake2b.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/blake2b.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/blake2b.o.d" -o ${OBJECTDIR}/_ext/1236907501/blake2b.o ../../wolfssl-3.7.0/wolfcrypt/src/blake2b.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/camellia.o: ../../wolfssl-3.7.0/wolfcrypt/src/camellia.c  .generated_files/flags/default/42a6779a2a751aefb28cd3266ad59651c4c76274 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/camellia.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/camellia.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/camellia.o.d" -o ${OBJECTDIR}/_ext/1236907501/camellia.o ../../wolfssl-3.7.0/wolfcrypt/src/camellia.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/chacha.o: ../../wolfssl-3.7.0/wolfcrypt/src/chacha.c  .generated_files/flags/default/67c846f42d4223a451297ba8e46253dfaa6d6c12 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/chacha.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/chacha.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/chacha.o.d" -o ${OBJECTDIR}/_ext/1236907501/chacha.o ../../wolfssl-3.7.0/wolfcrypt/src/chacha.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/chacha20_poly1305.o: ../../wolfssl-3.7.0/wolfcrypt/src/chacha20_poly1305.c  .generated_files/flags/default/86b28f2481b2c6fdf8e3973f479da2216c9092fa .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/chacha20_poly1305.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/chacha20_poly1305.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/chacha20_poly1305.o.d" -o ${OBJECTDIR}/_ext/1236907501/chacha20_poly1305.o ../../wolfssl-3.7.0/wolfcrypt/src/chacha20_poly1305.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/coding.o: ../../wolfssl-3.7.0/wolfcrypt/src/coding.c  .generated_files/flags/default/3934894d47b6372ce590613dc3dcf44b91b7d92a .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/coding.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/coding.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/coding.o.d" -o ${OBJECTDIR}/_ext/1236907501/coding.o ../../wolfssl-3.7.0/wolfcrypt/src/coding.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/compress.o: ../../wolfssl-3.7.0/wolfcrypt/src/compress.c  .generated_files/flags/default/27104f6785937d5144460824483f733553714c1e .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/compress.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/compress.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/compress.o.d" -o ${OBJECTDIR}/_ext/1236907501/compress.o ../../wolfssl-3.7.0/wolfcrypt/src/compress.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/curve25519.o: ../../wolfssl-3.7.0/wolfcrypt/src/curve25519.c  .generated_files/flags/default/ea25c19a01ae161833365912ea674d70196c30b .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/curve25519.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/curve25519.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/curve25519.o.d" -o ${OBJECTDIR}/_ext/1236907501/curve25519.o ../../wolfssl-3.7.0/wolfcrypt/src/curve25519.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/des3.o: ../../wolfssl-3.7.0/wolfcrypt/src/des3.c  .generated_files/flags/default/d4c7a28352807bea4bf73a341a96246d04da5733 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/des3.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/des3.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/des3.o.d" -o ${OBJECTDIR}/_ext/1236907501/des3.o ../../wolfssl-3.7.0/wolfcrypt/src/des3.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/dh.o: ../../wolfssl-3.7.0/wolfcrypt/src/dh.c  .generated_files/flags/default/6f16d1256939a95858133d7761e5dc1e79ff3e73 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/dh.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/dh.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/dh.o.d" -o ${OBJECTDIR}/_ext/1236907501/dh.o ../../wolfssl-3.7.0/wolfcrypt/src/dh.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/dsa.o: ../../wolfssl-3.7.0/wolfcrypt/src/dsa.c  .generated_files/flags/default/611ede9ae06046c64856787c9f949f5618727e98 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/dsa.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/dsa.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/dsa.o.d" -o ${OBJECTDIR}/_ext/1236907501/dsa.o ../../wolfssl-3.7.0/wolfcrypt/src/dsa.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/ecc.o: ../../wolfssl-3.7.0/wolfcrypt/src/ecc.c  .generated_files/flags/default/9567f16e5ed2d47cc52a848d24922ede598f2c9 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ecc.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ecc.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/ecc.o.d" -o ${OBJECTDIR}/_ext/1236907501/ecc.o ../../wolfssl-3.7.0/wolfcrypt/src/ecc.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/ecc_fp.o: ../../wolfssl-3.7.0/wolfcrypt/src/ecc_fp.c  .generated_files/flags/default/f838b56b0910a21069616ba7f58bcf36496c91fc .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ecc_fp.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ecc_fp.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/ecc_fp.o.d" -o ${OBJECTDIR}/_ext/1236907501/ecc_fp.o ../../wolfssl-3.7.0/wolfcrypt/src/ecc_fp.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/ed25519.o: ../../wolfssl-3.7.0/wolfcrypt/src/ed25519.c  .generated_files/flags/default/21558661ec166c7b2f5211640a2e86e1084772f9 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ed25519.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ed25519.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/ed25519.o.d" -o ${OBJECTDIR}/_ext/1236907501/ed25519.o ../../wolfssl-3.7.0/wolfcrypt/src/ed25519.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/error.o: ../../wolfssl-3.7.0/wolfcrypt/src/error.c  .generated_files/flags/default/6eaf16a846da65441df62264d506c44f07b0e4a5 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/error.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/error.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/error.o.d" -o ${OBJECTDIR}/_ext/1236907501/error.o ../../wolfssl-3.7.0/wolfcrypt/src/error.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/fe_low_mem.o: ../../wolfssl-3.7.0/wolfcrypt/src/fe_low_mem.c  .generated_files/flags/default/b21ddc6f9291ca6e2307a07055bdc0f73ad7d278 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/fe_low_mem.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/fe_low_mem.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/fe_low_mem.o.d" -o ${OBJECTDIR}/_ext/1236907501/fe_low_mem.o ../../wolfssl-3.7.0/wolfcrypt/src/fe_low_mem.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/fe_operations.o: ../../wolfssl-3.7.0/wolfcrypt/src/fe_operations.c  .generated_files/flags/default/11c7623c534a074b25221436b4fe44ca67ba9e1e .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/fe_operations.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/fe_operations.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/fe_operations.o.d" -o ${OBJECTDIR}/_ext/1236907501/fe_operations.o ../../wolfssl-3.7.0/wolfcrypt/src/fe_operations.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/ge_low_mem.o: ../../wolfssl-3.7.0/wolfcrypt/src/ge_low_mem.c  .generated_files/flags/default/8df111d6a4a46b9ddd7b1c4d73f2c191f6618a6e .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ge_low_mem.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ge_low_mem.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/ge_low_mem.o.d" -o ${OBJECTDIR}/_ext/1236907501/ge_low_mem.o ../../wolfssl-3.7.0/wolfcrypt/src/ge_low_mem.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/ge_operations.o: ../../wolfssl-3.7.0/wolfcrypt/src/ge_operations.c  .generated_files/flags/default/79e2856625b54e910bd006ee298fdbc486430ced .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ge_operations.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ge_operations.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/ge_operations.o.d" -o ${OBJECTDIR}/_ext/1236907501/ge_operations.o ../../wolfssl-3.7.0/wolfcrypt/src/ge_operations.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/hash.o: ../../wolfssl-3.7.0/wolfcrypt/src/hash.c  .generated_files/flags/default/56cb8cb28bc5fd0cc8c2ad418a3542923b7fa94f .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/hash.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/hash.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/hash.o.d" -o ${OBJECTDIR}/_ext/1236907501/hash.o ../../wolfssl-3.7.0/wolfcrypt/src/hash.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/hc128.o: ../../wolfssl-3.7.0/wolfcrypt/src/hc128.c  .generated_files/flags/default/42ae9068e83734ebfc60042b70f9296eb758f7a4 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/hc128.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/hc128.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/hc128.o.d" -o ${OBJECTDIR}/_ext/1236907501/hc128.o ../../wolfssl-3.7.0/wolfcrypt/src/hc128.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/hmac.o: ../../wolfssl-3.7.0/wolfcrypt/src/hmac.c  .generated_files/flags/default/71985c37c560db29526fb4eec6528fb69bd15840 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/hmac.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/hmac.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/hmac.o.d" -o ${OBJECTDIR}/_ext/1236907501/hmac.o ../../wolfssl-3.7.0/wolfcrypt/src/hmac.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/idea.o: ../../wolfssl-3.7.0/wolfcrypt/src/idea.c  .generated_files/flags/default/e5157495db0676cc23fecd6f80217f8edcc082d0 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/idea.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/idea.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/idea.o.d" -o ${OBJECTDIR}/_ext/1236907501/idea.o ../../wolfssl-3.7.0/wolfcrypt/src/idea.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/integer.o: ../../wolfssl-3.7.0/wolfcrypt/src/integer.c  .generated_files/flags/default/cc7c5c07438e1359ff83bd1789c766320c78c361 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/integer.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/integer.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/integer.o.d" -o ${OBJECTDIR}/_ext/1236907501/integer.o ../../wolfssl-3.7.0/wolfcrypt/src/integer.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/logging.o: ../../wolfssl-3.7.0/wolfcrypt/src/logging.c  .generated_files/flags/default/8fab3061fb05773d721d1ad388c3e3bc18378a2d .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/logging.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/logging.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/logging.o.d" -o ${OBJECTDIR}/_ext/1236907501/logging.o ../../wolfssl-3.7.0/wolfcrypt/src/logging.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/md2.o: ../../wolfssl-3.7.0/wolfcrypt/src/md2.c  .generated_files/flags/default/cfac1f17f9fe8155758dd23f7e741f644dbf6c65 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/md2.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/md2.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/md2.o.d" -o ${OBJECTDIR}/_ext/1236907501/md2.o ../../wolfssl-3.7.0/wolfcrypt/src/md2.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/md4.o: ../../wolfssl-3.7.0/wolfcrypt/src/md4.c  .generated_files/flags/default/795ca7ee01c973bf9e6c49962e181028911648af .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/md4.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/md4.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/md4.o.d" -o ${OBJECTDIR}/_ext/1236907501/md4.o ../../wolfssl-3.7.0/wolfcrypt/src/md4.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/md5.o: ../../wolfssl-3.7.0/wolfcrypt/src/md5.c  .generated_files/flags/default/657994df1bf0a5c4fec70999cc3dbbe90d3a61fc .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/md5.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/md5.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/md5.o.d" -o ${OBJECTDIR}/_ext/1236907501/md5.o ../../wolfssl-3.7.0/wolfcrypt/src/md5.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/memory.o: ../../wolfssl-3.7.0/wolfcrypt/src/memory.c  .generated_files/flags/default/2d8d309ff8224b228193a4a9599035dce7a99251 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/memory.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/memory.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/memory.o.d" -o ${OBJECTDIR}/_ext/1236907501/memory.o ../../wolfssl-3.7.0/wolfcrypt/src/memory.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/misc.o: ../../wolfssl-3.7.0/wolfcrypt/src/misc.c  .generated_files/flags/default/5abe2402a5560380b506fae03c84143aa5e02a3a .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/misc.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/misc.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/misc.o.d" -o ${OBJECTDIR}/_ext/1236907501/misc.o ../../wolfssl-3.7.0/wolfcrypt/src/misc.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/pkcs7.o: ../../wolfssl-3.7.0/wolfcrypt/src/pkcs7.c  .generated_files/flags/default/1847bcd8dc321c8e5bcadea59b4a78eec68210e2 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/pkcs7.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/pkcs7.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/pkcs7.o.d" -o ${OBJECTDIR}/_ext/1236907501/pkcs7.o ../../wolfssl-3.7.0/wolfcrypt/src/pkcs7.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/poly1305.o: ../../wolfssl-3.7.0/wolfcrypt/src/poly1305.c  .generated_files/flags/default/cb300716fac6716d9ac6de6ab27016a3570b2b1b .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/poly1305.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/poly1305.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/poly1305.o.d" -o ${OBJECTDIR}/_ext/1236907501/poly1305.o ../../wolfssl-3.7.0/wolfcrypt/src/poly1305.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/pwdbased.o: ../../wolfssl-3.7.0/wolfcrypt/src/pwdbased.c  .generated_files/flags/default/5fab497cb195bebf8562e6424d3250b144e1097f .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/pwdbased.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/pwdbased.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/pwdbased.o.d" -o ${OBJECTDIR}/_ext/1236907501/pwdbased.o ../../wolfssl-3.7.0/wolfcrypt/src/pwdbased.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/rabbit.o: ../../wolfssl-3.7.0/wolfcrypt/src/rabbit.c  .generated_files/flags/default/74ca140ce7e910aebeefaeff97070cad14b146fe .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/rabbit.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/rabbit.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/rabbit.o.d" -o ${OBJECTDIR}/_ext/1236907501/rabbit.o ../../wolfssl-3.7.0/wolfcrypt/src/rabbit.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/ripemd.o: ../../wolfssl-3.7.0/wolfcrypt/src/ripemd.c  .generated_files/flags/default/27f9e04ecbd3917cdab97541f95d4eb98c3926dc .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ripemd.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/ripemd.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/ripemd.o.d" -o ${OBJECTDIR}/_ext/1236907501/ripemd.o ../../wolfssl-3.7.0/wolfcrypt/src/ripemd.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/sha.o: ../../wolfssl-3.7.0/wolfcrypt/src/sha.c  .generated_files/flags/default/c0067567e404fe549020c3d3d24b31ce075deb76 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/sha.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/sha.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/sha.o.d" -o ${OBJECTDIR}/_ext/1236907501/sha.o ../../wolfssl-3.7.0/wolfcrypt/src/sha.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/sha256.o: ../../wolfssl-3.7.0/wolfcrypt/src/sha256.c  .generated_files/flags/default/acc741362bf3ee0ba701dea039b1231b30a53c6a .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/sha256.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/sha256.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/sha256.o.d" -o ${OBJECTDIR}/_ext/1236907501/sha256.o ../../wolfssl-3.7.0/wolfcrypt/src/sha256.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/sha512.o: ../../wolfssl-3.7.0/wolfcrypt/src/sha512.c  .generated_files/flags/default/6ca79017f006f20f6ad41eae29560fbf70950742 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/sha512.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/sha512.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/sha512.o.d" -o ${OBJECTDIR}/_ext/1236907501/sha512.o ../../wolfssl-3.7.0/wolfcrypt/src/sha512.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/srp.o: ../../wolfssl-3.7.0/wolfcrypt/src/srp.c  .generated_files/flags/default/c3a8058de93195207bc78eaf85b2f47d31b5730c .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/srp.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/srp.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/srp.o.d" -o ${OBJECTDIR}/_ext/1236907501/srp.o ../../wolfssl-3.7.0/wolfcrypt/src/srp.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/tfm.o: ../../wolfssl-3.7.0/wolfcrypt/src/tfm.c  .generated_files/flags/default/6a2bbc3fd1a9a1cce3aca8d626333dba7bdb4392 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/tfm.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/tfm.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/tfm.o.d" -o ${OBJECTDIR}/_ext/1236907501/tfm.o ../../wolfssl-3.7.0/wolfcrypt/src/tfm.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/w_random.o: ../../wolfssl-3.7.0/wolfcrypt/src/w_random.c  .generated_files/flags/default/ef918b85e9269c522cc1a2dcb61e21e50070f0b6 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/w_random.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/w_random.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/w_random.o.d" -o ${OBJECTDIR}/_ext/1236907501/w_random.o ../../wolfssl-3.7.0/wolfcrypt/src/w_random.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/w_rsa.o: ../../wolfssl-3.7.0/wolfcrypt/src/w_rsa.c  .generated_files/flags/default/b9219f63edf0e954b5d957c93c9176cbeaf964be .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/w_rsa.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/w_rsa.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/w_rsa.o.d" -o ${OBJECTDIR}/_ext/1236907501/w_rsa.o ../../wolfssl-3.7.0/wolfcrypt/src/w_rsa.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/wc_encrypt.o: ../../wolfssl-3.7.0/wolfcrypt/src/wc_encrypt.c  .generated_files/flags/default/5b58faa7dad9dd50d2f54d518a932170ce8218a9 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/wc_encrypt.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/wc_encrypt.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/wc_encrypt.o.d" -o ${OBJECTDIR}/_ext/1236907501/wc_encrypt.o ../../wolfssl-3.7.0/wolfcrypt/src/wc_encrypt.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1236907501/wc_port.o: ../../wolfssl-3.7.0/wolfcrypt/src/wc_port.c  .generated_files/flags/default/624a4622d850dc5a1f726933e0456f66326cde61 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1236907501" 
	@${RM} ${OBJECTDIR}/_ext/1236907501/wc_port.o.d 
	@${RM} ${OBJECTDIR}/_ext/1236907501/wc_port.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1236907501/wc_port.o.d" -o ${OBJECTDIR}/_ext/1236907501/wc_port.o ../../wolfssl-3.7.0/wolfcrypt/src/wc_port.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/310630624/crl.o: ../../wolfssl-3.7.0/src/crl.c  .generated_files/flags/default/86a53c0191e06df536d97a78ad79b4de6aec48fe .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/310630624" 
	@${RM} ${OBJECTDIR}/_ext/310630624/crl.o.d 
	@${RM} ${OBJECTDIR}/_ext/310630624/crl.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/310630624/crl.o.d" -o ${OBJECTDIR}/_ext/310630624/crl.o ../../wolfssl-3.7.0/src/crl.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/310630624/internal.o: ../../wolfssl-3.7.0/src/internal.c  .generated_files/flags/default/7501ee06511af63d4d65ed4f9ff60707f04fd9b .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/310630624" 
	@${RM} ${OBJECTDIR}/_ext/310630624/internal.o.d 
	@${RM} ${OBJECTDIR}/_ext/310630624/internal.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/310630624/internal.o.d" -o ${OBJECTDIR}/_ext/310630624/internal.o ../../wolfssl-3.7.0/src/internal.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/310630624/io.o: ../../wolfssl-3.7.0/src/io.c  .generated_files/flags/default/d311cced2a813bb6d9497d66db04e5daced7308f .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/310630624" 
	@${RM} ${OBJECTDIR}/_ext/310630624/io.o.d 
	@${RM} ${OBJECTDIR}/_ext/310630624/io.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/310630624/io.o.d" -o ${OBJECTDIR}/_ext/310630624/io.o ../../wolfssl-3.7.0/src/io.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/310630624/keys.o: ../../wolfssl-3.7.0/src/keys.c  .generated_files/flags/default/41d1ecc24ee61675309776b40b1c44ac9fbe221e .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/310630624" 
	@${RM} ${OBJECTDIR}/_ext/310630624/keys.o.d 
	@${RM} ${OBJECTDIR}/_ext/310630624/keys.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/310630624/keys.o.d" -o ${OBJECTDIR}/_ext/310630624/keys.o ../../wolfssl-3.7.0/src/keys.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/310630624/ocsp.o: ../../wolfssl-3.7.0/src/ocsp.c  .generated_files/flags/default/262ba8f7e609195b470b675edc8067aa709bcb4d .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/310630624" 
	@${RM} ${OBJECTDIR}/_ext/310630624/ocsp.o.d 
	@${RM} ${OBJECTDIR}/_ext/310630624/ocsp.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/310630624/ocsp.o.d" -o ${OBJECTDIR}/_ext/310630624/ocsp.o ../../wolfssl-3.7.0/src/ocsp.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/310630624/tls.o: ../../wolfssl-3.7.0/src/tls.c  .generated_files/flags/default/f25a31985492efe1891ce2ecb1e9ff8a7f1e9f4c .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/310630624" 
	@${RM} ${OBJECTDIR}/_ext/310630624/tls.o.d 
	@${RM} ${OBJECTDIR}/_ext/310630624/tls.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/310630624/tls.o.d" -o ${OBJECTDIR}/_ext/310630624/tls.o ../../wolfssl-3.7.0/src/tls.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/310630624/w_ssl.o: ../../wolfssl-3.7.0/src/w_ssl.c  .generated_files/flags/default/79a9f0ab84f3d9a98fb74b900b46bf923a7a5846 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/310630624" 
	@${RM} ${OBJECTDIR}/_ext/310630624/w_ssl.o.d 
	@${RM} ${OBJECTDIR}/_ext/310630624/w_ssl.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/310630624/w_ssl.o.d" -o ${OBJECTDIR}/_ext/310630624/w_ssl.o ../../wolfssl-3.7.0/src/w_ssl.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1472/CustomHTTPApp.o: ../CustomHTTPApp.c  .generated_files/flags/default/6096a68b73b802ec610e6a050537fc1a01f27bb0 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1472" 
	@${RM} ${OBJECTDIR}/_ext/1472/CustomHTTPApp.o.d 
	@${RM} ${OBJECTDIR}/_ext/1472/CustomHTTPApp.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O2 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1472/CustomHTTPApp.o.d" -o ${OBJECTDIR}/_ext/1472/CustomHTTPApp.o ../CustomHTTPApp.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1472/CustomSNMPApp.o: ../CustomSNMPApp.c  .generated_files/flags/default/aee76e971ebb69b3c1fca50d05c630e05ce78038 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1472" 
	@${RM} ${OBJECTDIR}/_ext/1472/CustomSNMPApp.o.d 
	@${RM} ${OBJECTDIR}/_ext/1472/CustomSNMPApp.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O2 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1472/CustomSNMPApp.o.d" -o ${OBJECTDIR}/_ext/1472/CustomSNMPApp.o ../CustomSNMPApp.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1472/Main.o: ../Main.c  .generated_files/flags/default/9794d2681717066f6df9ee125ea5a3747db095 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1472" 
	@${RM} ${OBJECTDIR}/_ext/1472/Main.o.d 
	@${RM} ${OBJECTDIR}/_ext/1472/Main.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1472/Main.o.d" -o ${OBJECTDIR}/_ext/1472/Main.o ../Main.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1472/SMTPApp.o: ../SMTPApp.c  .generated_files/flags/default/f35c90c0ff461d5473e53985321d6e1b12319514 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1472" 
	@${RM} ${OBJECTDIR}/_ext/1472/SMTPApp.o.d 
	@${RM} ${OBJECTDIR}/_ext/1472/SMTPApp.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1472/SMTPApp.o.d" -o ${OBJECTDIR}/_ext/1472/SMTPApp.o ../SMTPApp.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1472/CustomSSLCert.o: ../CustomSSLCert.c  .generated_files/flags/default/14489a592dd37a63547e9d13c50b73bd445acc7b .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1472" 
	@${RM} ${OBJECTDIR}/_ext/1472/CustomSSLCert.o.d 
	@${RM} ${OBJECTDIR}/_ext/1472/CustomSSLCert.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1472/CustomSSLCert.o.d" -o ${OBJECTDIR}/_ext/1472/CustomSSLCert.o ../CustomSSLCert.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1472/GenericTCPServer.o: ../GenericTCPServer.c  .generated_files/flags/default/7325c874896933114b1004040bd1c0e226edd0f3 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1472" 
	@${RM} ${OBJECTDIR}/_ext/1472/GenericTCPServer.o.d 
	@${RM} ${OBJECTDIR}/_ext/1472/GenericTCPServer.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1472/GenericTCPServer.o.d" -o ${OBJECTDIR}/_ext/1472/GenericTCPServer.o ../GenericTCPServer.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1472/UDPMulticastServer.o: ../UDPMulticastServer.c  .generated_files/flags/default/ec513e6ac005770937cfc31a675e1ef1873eb274 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1472" 
	@${RM} ${OBJECTDIR}/_ext/1472/UDPMulticastServer.o.d 
	@${RM} ${OBJECTDIR}/_ext/1472/UDPMulticastServer.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1472/UDPMulticastServer.o.d" -o ${OBJECTDIR}/_ext/1472/UDPMulticastServer.o ../UDPMulticastServer.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1472/BerkeleyTCPClient.o: ../BerkeleyTCPClient.c  .generated_files/flags/default/ff88e51cc52c2ef27ce0f739aa2e8e3a8cdb6615 .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1472" 
	@${RM} ${OBJECTDIR}/_ext/1472/BerkeleyTCPClient.o.d 
	@${RM} ${OBJECTDIR}/_ext/1472/BerkeleyTCPClient.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1472/BerkeleyTCPClient.o.d" -o ${OBJECTDIR}/_ext/1472/BerkeleyTCPClient.o ../BerkeleyTCPClient.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/1472/UDPMulticastClient.o: ../UDPMulticastClient.c  .generated_files/flags/default/4f76c67dfd7dcc66fd82d2254a8099e644ceb7bf .generated_files/flags/default/f2d2849a63ebd9d9bb029b271492fb5470a4c3d1
	@${MKDIR} "${OBJECTDIR}/_ext/1472" 
	@${RM} ${OBJECTDIR}/_ext/1472/UDPMulticastClient.o.d 
	@${RM} ${OBJECTDIR}/_ext/1472/UDPMulticastClient.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O1 -fno-common -DCFG_INCLUDE_EX16_ENC624 -I".." -I"../../../microchip/include" -I"../../microchip/include" -I"../Configs" -I"../../../PIC32_SMART_IO/Microchip/Include/TCPIP_Stack" -I"../../../PIC32_SMART_IO/Microchip/Include" -I"." -I"../../wolfssl-3.7.0" -I"../../wolfssl-3.7.0/src" -I"../../wolfssl-3.7.0/wolfcrypt/src" -I"../../wolfssl-3.7.0/wolfssl" -I"../../wolfssl-3.7.0/wolfssl/wolfcrypt" -MP -MMD -MF "${OBJECTDIR}/_ext/1472/UDPMulticastClient.o.d" -o ${OBJECTDIR}/_ext/1472/UDPMulticastClient.o ../UDPMulticastClient.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
endif

# ------------------------------------------------------------------------------------
# Rules for buildStep: compileCPP
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
else
endif

# ------------------------------------------------------------------------------------
# Rules for buildStep: link
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
dist/${CND_CONF}/${IMAGE_TYPE}/PIC32_SMART_IO_TLS_DNP.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}: ${OBJECTFILES}  nbproject/Makefile-${CND_CONF}.mk  ../../Microchip/TCPIP_Stack/AES_PIC32MX.a ../../Microchip/TCPIP_Stack/BigInt_helper_coff.a ../../Microchip/TCPIP_Stack/BigInt_helper_elf.a  ../../linker_scripts/app_32MX795F512L.ld
	@${MKDIR} dist/${CND_CONF}/${IMAGE_TYPE} 
	${MP_CC} $(MP_EXTRA_LD_PRE) -g   -mprocessor=$(MP_PROCESSOR_OPTION)  -o dist/${CND_CONF}/${IMAGE_TYPE}/PIC32_SMART_IO_TLS_DNP.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX} ${OBJECTFILES_QUOTED_IF_SPACED}    ..\..\Microchip\TCPIP_Stack\AES_PIC32MX.a ..\..\Microchip\TCPIP_Stack\BigInt_helper_coff.a ..\..\Microchip\TCPIP_Stack\BigInt_helper_elf.a      -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)      -Wl,--defsym=__MPLAB_BUILD=1$(MP_EXTRA_LD_POST)$(MP_LINKER_FILE_OPTION),--defsym=__MPLAB_DEBUG=1,--defsym=__DEBUG=1,-D=__DEBUG_D,--defsym=_min_heap_size=92160,--defsym=_min_stack_size=4096,--no-check-sections,--gc-sections,-L"..",-L".",-Map="${DISTDIR}/PIC32_SMART_IO_TLS.X.${IMAGE_TYPE}.map",--memorysummary,dist/${CND_CONF}/${IMAGE_TYPE}/memoryfile.xml 
	
else
dist/${CND_CONF}/${IMAGE_TYPE}/PIC32_SMART_IO_TLS_DNP.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}: ${OBJECTFILES}  nbproject/Makefile-${CND_CONF}.mk  ../../Microchip/TCPIP_Stack/AES_PIC32MX.a ../../Microchip/TCPIP_Stack/BigInt_helper_coff.a ../../Microchip/TCPIP_Stack/BigInt_helper_elf.a ../../linker_scripts/app_32MX795F512L.ld
	@${MKDIR} dist/${CND_CONF}/${IMAGE_TYPE} 
	${MP_CC} $(MP_EXTRA_LD_PRE)  -mprocessor=$(MP_PROCESSOR_OPTION)  -o dist/${CND_CONF}/${IMAGE_TYPE}/PIC32_SMART_IO_TLS_DNP.X.${IMAGE_TYPE}.${DEBUGGABLE_SUFFIX} ${OBJECTFILES_QUOTED_IF_SPACED}    ..\..\Microchip\TCPIP_Stack\AES_PIC32MX.a ..\..\Microchip\TCPIP_Stack\BigInt_helper_coff.a ..\..\Microchip\TCPIP_Stack\BigInt_helper_elf.a      -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -Wl,--defsym=__MPLAB_BUILD=1$(MP_EXTRA_LD_POST)$(MP_LINKER_FILE_OPTION),--defsym=_min_heap_size=92160,--defsym=_min_stack_size=4096,--no-check-sections,--gc-sections,-L"..",-L".",-Map="${DISTDIR}/PIC32_SMART_IO_TLS.X.${IMAGE_TYPE}.map",--memorysummary,dist/${CND_CONF}/${IMAGE_TYPE}/memoryfile.xml 
	${MP_CC_DIR}\\xc32-bin2hex dist/${CND_CONF}/${IMAGE_TYPE}/PIC32_SMART_IO_TLS_DNP.X.${IMAGE_TYPE}.${DEBUGGABLE_SUFFIX} 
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
