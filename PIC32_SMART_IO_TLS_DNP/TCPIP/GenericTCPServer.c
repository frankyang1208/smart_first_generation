/*********************************************************************
 *
 *	Generic TCP Server Application
 *  Module for Microchip TCP/IP Stack
 
 *********************************************************************
 * FileName:        GenericTCPServer.c
 * Dependencies:    TCP
 * Processor:       PIC18, PIC24F, PIC24H, dsPIC30F, dsPIC33F, PIC32
 * Compiler:        Microchip C32 v1.05 or higher
 
 * Company:         RLH Industries, Inc.
 *
 * Author               Date           Comment
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Frank K. Yang     	5/15/2013       Initial
 ********************************************************************/
 #define __GENERICTCPSERVER_C

#include "TCPIPConfig.h"

#include "TCPIP_Stack/TCPIP.h"
#include "application.h"


extern IP_ADDR Receiver_IP[];

#define MAX_SERVER_CONNECTIONS    (1u)

/*****************************************************************************
  Function:
	void GenericTCPServer(void)

  Summary:


  Description:
	This function implements a TCP server.  The function is invoked
	periodically by the stack to listen for incoming connections.  When a 
	connection is made, the server reads all incoming data.
	
 Precondition:
	TCP is initialized.

  Parameters:
	None

  Returns:
  	None
  ***************************************************************************/

void GenericTCPServer(void)
{
	static BYTE  GroupNum;
	int          length;
	SOCKET_INFO  *remoteSockInfo;
	static WORD  FirstTimesRev = TRUE;
  static BYTE  ReplyBuffer[4] ={0x06, 0x06, 0x06, 0x06};
  static DWORD WaitTimer = 0;
  static DWORD PeriodCheckTimer = 0;
  static DWORD WaitTimer2 = 0;
  static BYTE  FirstTimeConnection = TRUE;
  static BYTE  AlreadyLostMacLink = FALSE;
  WORD         wMaxGet;

	if (ServerSocket.TCPServerState != SM_HOME && ServerSocket.Socket== INVALID_SOCKET)
	{
	     ServerSocket.TCPServerState = SM_HOME;
	     return;
	}
	
	switch(ServerSocket.TCPServerState)
	{
		case SM_HOME:
			// Allocate a socket for this server to listen and accept connections on
			ServerSocket.Socket = TCPOpen(0, TCP_OPEN_SERVER, SocketPort[0], TCP_PURPOSE_GENERIC_TCP_SERVER);
			if(ServerSocket.Socket == INVALID_SOCKET)
         break;
			ServerSocket.TCPServerState = SM_LISTENING;
			WaitTimer = TickGet();
			break;
			
    case SM_LISTENING:
			// See if anyone is connected to us
			if (ServerSocket.IsBuildConnection ) 
      {
          TCPClose(ServerSocket.Socket);
          ServerSocket.IsBuildConnection = FALSE;
          ServerSocket.ValidConnection = FALSE;
			    ServerSocket.TCPServerState = SM_HOME;
          break;		
      } 
			
			if (!MACIsLinked())
			{
			    if (!AlreadyLostMacLink)
			    {
			    	  ServerSocket.ValidConnection = FALSE;
			        FirstTimeConnection = TRUE;
			    	  AlreadyLostMacLink = TRUE;
			    	  WaitTimer2 = TickGet();
			    }
			    else 
			    {
			    	  if (TickGet() - WaitTimer2 > 10 * TICK_SECOND)
			    	  {
			    	     TCPClose(ServerSocket.Socket);	
			    	     ServerSocket.TCPServerState = SM_HOME;
			    	     WaitTimer2 = TickGet();
			    	  }
			    }
			    break;
			}  //  end if (!MACIsLinked())
			
			if (AlreadyLostMacLink)
			     AlreadyLostMacLink = FALSE;
			if (FirstTimeConnection)
			{
			   FirstTimeConnection = FALSE;	
			   WaitTimer = TickGet();
			}
			
			if(!TCPIsConnected(ServerSocket.Socket))
			{
			       break;
			}
      if (Receiver_IP[0].Val != 0x0000ul) 
      { 
             remoteSockInfo = TCPGetRemoteInfo(ServerSocket.Socket);
			       if  (remoteSockInfo->remote.IPAddr.Val != Receiver_IP[0].Val) 
			       {
			              if (TickGet() - WaitTimer > 18 * TICK_SECOND)
			              {
                        ServerSocket.ValidConnection = FALSE;
			              }
			              break;
			       }
			       WaitTimer = TickGet();
		  }
			
			wMaxGet = TCPIsGetReady(ServerSocket.Socket);// Get TCP RX FIFO byte count
			
			length = TCPGetArray(ServerSocket.Socket, RxBuffer, 6);
			if (length == 0)
			{
            if (ServerSocket.ValidConnection)
            {
               if (TickGet() - PeriodCheckTimer > 17 * TICK_SECOND)
			         {
				           TCPClose(ServerSocket.Socket);
                   ServerSocket.ValidConnection = FALSE;
			             ServerSocket.TCPServerState = SM_HOME;
			         }
			      } 
			      break;				
			}
			else if (length < 0)
			{
			     TCPClose(ServerSocket.Socket);
           ServerSocket.ValidConnection = FALSE;
			     ServerSocket.TCPServerState = SM_HOME;
			     break;
			}
		
			ServerSocket.ValidConnection = TRUE;	
			PeriodCheckTimer = TickGet();
			
			if (FirstTimesRev)
			{
			   GroupNum = RxBuffer[0];
			   FirstTimesRev = FALSE;
			}
			else 
			{
			   if (GroupNum == RxBuffer[0])
			   {
             TCPPutArray(ServerSocket.Socket, ReplyBuffer, 5);
             // break;
         }
			   GroupNum = RxBuffer[0];
			}
			
			RxBuffer[length] = '\0';
      ServerSocket.IsRxNewPacket = TRUE;
			TCPPutArray(ServerSocket.Socket, ReplyBuffer, 4);
			break;
        
		case SM_CLOSING:
			// Close the socket connection.
      TCPClose(ServerSocket.Socket);
			ServerSocket.TCPServerState = SM_HOME;
			break;
	} //end switch
}



