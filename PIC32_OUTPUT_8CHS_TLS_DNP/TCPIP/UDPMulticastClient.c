/*********************************************************************
 *
 *	Generic UDP Multicast Application
 *      Module for Microchip TCP/IP Stack
 
 ********************************************************************************************************
 * FileName:        UDPMulticastClient.c
 * Dependencies:    UDP
 * Processor:       PIC24F
 * Compiler:        Microchip C30 v3.12 or higher
 *Description:
     To receive multicast packets, you must do 3 things:
     1. Calculate the MAC address that corresponds to given multicast IP address. 
     2. Call the SetRXHashTableEntry() function in ENCX24J600.c.  This will enable the hardware to
        receive on the given multicast MAC address (and many others due to hash collisions, although
        this is normally of no significant consequence).  See the comment block at the top of 
        this function as it is disabled by default to save code space.  At this point, you will start 
        receiving packets sent to 225.0.0.37 if there is no hardware between the sending node and your
        receiver which purposely discards the packets. It won't work on all networks and hardware until you:
     3. Implement the IGMP protocol (http://tools.ietf.org/html/rfc3376) and send out a subscription 
        request to receive on the specified IP address. The subscription request tells all multicast-aware 
        switches and routers that you want the given traffic and to not discard it. If you don't implement
        GMP multicast-aware devices will likely discard your traffic while cheaper multicast-unaware devices 
        will likely treat it like broadcast traffic, forwarding it to all ports.
         
* Author               Date    Comment
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Frank K. Yang     3/14/14   Original        (Rev 1.0)         
 *********************************************************************************************************/
 
 
#define __UDPMULTICASTCLIENT_C

#include "TCPIPConfig.h"

#include "TCPIP_Stack/TCPIP.h"
#include "application.h"
#include "main.h"


extern BOOL CheckIsValidMulticastIP(IP_ADDR addr);


static DWORD WaitTimer = 0;
#define WAIT_IGMP_REPORT     (5ul)

/*****************************************************************************
  Function:
	void GenericTCPServer(void)

  Summary:
	Implements a UDP multicast.

  Description:


  Precondition:
	UDP is initialized.

  Parameters:
	None

  Returns:
  	None
  ***************************************************************************/

void GenericUDPMulticastClient(void)
{
	//WORD wMaxGet, wMaxPut;
	static UDP_SOCKET  MySocket = INVALID_SOCKET;
	static enum _UDPClientState
	{
		SM_SET_MULTICAST = 0,
		SM_UDP_HOME,
		SM_UDP_OPEN,
		SM_UDP_SEND
	} UDPClientState = SM_SET_MULTICAST;
	
	NODE_INFO remoteSockInfo;
	
	static DWORD KeepTalkingTimer = 0; 
	
	switch(UDPClientState)
	{
		
		   case SM_SET_MULTICAST:
		          if (!IsSynEvent2Output)
		               return;		
		          ClearRxHashTableEntry(); //clear previous MAC from Hash table
                          IGMPV2Init();  //put all hosts(224.0.0.1) and all routers(224.0.0.2) to hash table again
                          IGMPIP2MulticastMAC(MulticastIP, &remoteSockInfo);
                          SetRXHashTableEntry(remoteSockInfo.MACAddr);
		          UDPClientState = SM_UDP_HOME;
		          //break;
		   case SM_UDP_HOME:
              IGMPIP2MulticastMAC(MulticastIP, &remoteSockInfo);
			        MySocket = UDPOpenEx((DWORD)(PTR_BASE)&remoteSockInfo, UDP_OPEN_NODE_INFO, MulticastPort, MulticastPort);
			        if(MySocket == INVALID_UDP_SOCKET)
                    break;
			        UDPClientState = SM_UDP_OPEN;
			        //break;
		
	       case SM_UDP_OPEN:
			        if(UDPIsOpened(MySocket) == TRUE)
			        {
			        	UDPClientState =  SM_UDP_SEND;
			        }
			        else if(UDPIsClosed(MySocket) == TRUE)
			        {
			           MySocket = INVALID_UDP_SOCKET;
			           UDPClientState =  SM_UDP_HOME;
			        }
			        break;		
         case SM_UDP_SEND:
              if (MulticastSocket.IsBuildConnection || !IsSynEvent2Output) 
              {
                  UDPClose(MySocket);
			            UDPClientState = SM_SET_MULTICAST;
                  MulticastSocket.IsBuildConnection = FALSE;
                  WaitTimer = TickGet();
                  if (!IsSynEvent2Output) 
                       ClearRxHashTableEntry(); 
                  return;		
              }
               
			        if (MulticastSocket.IsSendEvent2Slave == FALSE)
              {
               	  if (TickGet() - KeepTalkingTimer < 15 * TICK_SECOND)  //every 15s multicast the message again.
               	  {
               	     break; 
               	  }
              }
			
			        if(UDPIsPutReady(MySocket))
			        {
			           UDPPutArray(SocketBuffer, 10);	
 			           UDPFlush();
 			           MulticastSocket.IsSendEvent2Slave = FALSE;
 			           KeepTalkingTimer = TickGet();
			        }
 			        else 
 			        {
 			        	 UDPClose(MySocket);
			        	 UDPClientState = SM_UDP_HOME;
			        	 MySocket = INVALID_UDP_SOCKET;
			        	 break;
			        }
			        
			        break;

	}

}


