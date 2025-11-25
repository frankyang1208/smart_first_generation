/*********************************************************************
 *
 *                  IGMP Module Defs for Microchip TCP/IP Stack
 *
 *********************************************************************
 * FileName:        IGMP.h
 * Dependencies:    StackTsk.h
 *                  IP.h
 *                  MAC.h
 * Processor:       PIC24F
 * Compiler:        Microchip C30 v3.12 or higher
 * Company:         RLH Industries, Inc.
 *
 *
 *
 * Author               Date    	Comment
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Frank K Yang		03/17/14	Original
 ********************************************************************/
#ifndef __IGMP_H
#define __IGMP_H

#define INIT_JOIN_REPORT               (0u)
#define DELAY_JOIN_REPORT              (1u)
#define PERIOD_JOIN_REPORT             (2u)

void IGMPV2Init(void);
void IGMPIP2MulticastMAC(IP_ADDR ipaddress, NODE_INFO *remoteSockInfo);
//void IGMPJoinGroup(IP_ADDR ipaddress);
void IGMPJoinGroup(BYTE Type);
//void IGMPLeaveGroup(IP_ADDR ipaddress);
void IGMPLeaveGroup(void);
void ClearRxHashTableEntry(void);
void IGMPReport(IP_ADDR ipaddress, BYTE vType, BYTE vVersion, BYTE Response);
void IGMPHeardReport(void);
void IGMPHeardQuery(void);
BOOL IGMPProcess(NODE_INFO *remoteNode, WORD len);
void IGMPFlush(void);
void IGMPTask(void);

extern IP_ADDR MulticastIP;
extern IP_ADDR LeaveMulticastIP;

extern BYTE IsMulticast;
extern BOOL CheckIsValidMulticastIP(IP_ADDR addr);

extern WORD MulticastPort;

#endif
