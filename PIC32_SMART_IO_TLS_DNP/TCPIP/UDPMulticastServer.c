/*********************************************************************
 *
 *	Generic UDP Multicast Application
 *      Module for Microchip TCP/IP Stack
 
 ********************************************************************************************************
 * FileName:        UDPMulticastServer.c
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
         
* Author               Date     Comment
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Frank K. Yang     4/2/2014   Original        (Rev 1.0)         
 *********************************************************************************************************/
 
 
#define __UDPMULTICASTSERVER_C

#include "TCPIPConfig.h"

#include "TCPIP_Stack/TCPIP.h"
#include "application.h"
#include "main.h"

#if defined(STACK_USE_IGMPV2) 

extern IP_ADDR ReceiverIP[];
extern WORD    SocketPort[];
extern BOOL    CheckIsValidMulticastIP(IP_ADDR addr);
static DWORD   WaitTimer = 0;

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

void GenericUDPMulticastServer(void)
{
	//WORD wMaxGet, wMaxPut;
	static UDP_SOCKET MySocket = INVALID_SOCKET;
	static DWORD      KeepTalkingTimer = 0;
	NODE_INFO         remoteNodeInfo;
	BYTE              length;
		
	static enum _UDPServerState
	{
		SM_SET_MULTICAST = 0,
		SM_UDP_HOME,
		SM_UDP_LISTEN,
		SM_UDP_CLOSE
	} UDPServerState = SM_SET_MULTICAST;

	switch(UDPServerState)
	{
		
		case SM_SET_MULTICAST:
		        ClearRxHashTableEntry(); //clear previous MAC from Hash table
            IGMPV2Init();  //put all hosts(224.0.0.1) and all routers(224.0.0.2) to hash table again
            IGMPIP2MulticastMAC(MulticastIP, &remoteNodeInfo);
            SetRXHashTableEntry(remoteNodeInfo.MACAddr);
            IsMulticastLinked = FALSE;
            UDPServerState = SM_UDP_HOME;
		       // break;
		
		case SM_UDP_HOME:
			     MySocket = UDPOpenEx((DWORD)(PTR_BASE)&remoteNodeInfo, UDP_OPEN_NODE_INFO, MulticastPort, MulticastPort);
			     if(MySocket == INVALID_UDP_SOCKET)
                   break;
			     UDPServerState = SM_UDP_LISTEN;
			     break;
		
	  case SM_UDP_LISTEN:
	        if (Multicast_IsBuildConnection) 
          {
              UDPClose(MySocket);
			        UDPServerState = SM_SET_MULTICAST;
              Multicast_IsBuildConnection = FALSE;
              WaitTimer = TickGet();
              return;		
          }
			    // Do nothing if no data is waiting
			    if(!UDPIsGetReady(MySocket))
			    {
			    	   if (TickGet() - KeepTalkingTimer > 16 * TICK_SECOND)
			    	   {
			    	       IsMulticastLinked = FALSE;
			    	       KeepTalkingTimer = TickGet();
			         }
			    	   return;
			    }
			    
		      if (UDPSocketInfo[MySocket].remotePort != MulticastPort )
			    {
			    	// If the remote port (sender's src port)
			    	// is not Our specified port3), then it is a multicast query
			    	if (TickGet() - KeepTalkingTimer > 16 * TICK_SECOND)
			    	{
			    	    IsMulticastLinked = FALSE;
			    	    KeepTalkingTimer = TickGet();
			      }
			    	return;
			    }
			    else
			    {
			        //Take out data from the 0 offset of the buffer
               UDPSetRxBuffer(0);  
	             length = UDPGetArray(RxBuffer, 10);
	             RxBuffer[length] = '\0';
	             IsMulticastLinked = TRUE;
	             KeepTalkingTimer = TickGet();
			    }
			
    case SM_UDP_CLOSE:
			    break;
	}
}

#endif  //#if defined(STACK_USE_IGMPV2)
