/*********************************************************************
 *
 *	Generic TCP Server Application
 *  Module for Microchip TCP/IP Stack
 
 *********************************************************************
 * FileName:        GenericTCPServer.c
 * Dependencies:    TCP
 * Processor:       PIC18, PIC24F, PIC24H, dsPIC30F, dsPIC33F, PIC32
 * Compiler:        Microchip C32 v1.05 or higher
 *					Microchip C30 v3.12 or higher
 *					Microchip C18 v3.30 or higher
 *					HI-TECH PICC-18 PRO 9.63PL2 or higher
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



/*****************************************************************************
  Function:
	void GenericTCPServer(void)

  Summary:


  Description:
	This function implements a TCP server.  The function is invoked
	periodically by the stack to listen for incoming connections.  When a 
	connection is made, the server reads all incoming data, transforms it
	to uppercase, and echos it back.
	
	This example can be used as a model for many TCP server applications.

  Precondition:
	TCP is initialized.

  Parameters:
	None

  Returns:
  	None
  ***************************************************************************/

void GenericTCPServer(void)
{
	//static TCP_SOCKET  MySocket[3] = {INVALID_SOCKET};
	static BYTE  GroupNum;
	int          length;
	SOCKET_INFO  *remoteSockInfo;
	static WORD  FirstTimesRev[8] = {TRUE};
  static BYTE  ReplyBuffer[4] ={0x06, 0x06, 0x06, 0x06};
  static DWORD WaitTimer[8] = {0};
  static DWORD PeriodCheckTimer[8] = {0};
  static DWORD WaitTimer2[8] = {0};
  static BYTE  FirstTimeConnection[8] = {TRUE};
  static BYTE  AlreadyLostMacLink[8] = {FALSE};
  WORD         wMaxGet;
  BYTE         i;
      if (IsResetAppSocket)
      {
      	  ResetAppSocket();
      	  IsResetAppSocket = FALSE;
      }
      
      for (i=0; i<MaxServerConnection; i++)
      {
	       if (ServerSocket[i].TCPServerState != SM_HOME && ServerSocket[i].Socket== INVALID_SOCKET)
	       {
	            ServerSocket[i].TCPServerState = SM_HOME;
	            continue;
	       }
	       
	       switch(ServerSocket[i].TCPServerState)
	       {
	        	case SM_HOME:
	        		// Allocate a socket for this server to listen and accept connections on
	        		ServerSocket[i].Socket = TCPOpen(0, TCP_OPEN_SERVER, SocketPort, TCP_PURPOSE_GENERIC_TCP_SERVER);
	        		if(ServerSocket[i].Socket == INVALID_SOCKET)
                 break;
	        		ServerSocket[i].TCPServerState = SM_LISTENING;
	        		WaitTimer[i] = TickGet();
	        		break;
	        		
            case SM_LISTENING:
	        		// See if anyone is connected to us
	        		if (ServerSocket[i].IsBuildConnection ) 
              {
                  TCPClose(ServerSocket[i].Socket);
                  ServerSocket[i].IsBuildConnection = FALSE;
                  ServerSocket[i].ValidConnection = FALSE;
	        		    ServerSocket[i].TCPServerState = SM_HOME;
                  break;		
              } 
	        		
	        		if (!MACIsLinked())
	        		{
	        		    if (!AlreadyLostMacLink[i])
	        		    {
	        		    	ServerSocket[i].ValidConnection = FALSE;
	        		      FirstTimeConnection[i] = TRUE;
	        		    	AlreadyLostMacLink[i] = TRUE;
	        		    	WaitTimer2[i] = TickGet();
	        		    }
	        		    else 
	        		    {
	        		    	if (TickGet() - WaitTimer2[i] > 10 * TICK_SECOND)
	        		    	{
	        		    	   TCPClose(ServerSocket[i].Socket);	
	        		    	   ServerSocket[i].TCPServerState = SM_HOME;
	        		    	   WaitTimer2[i] = TickGet();
	        		    	}
	        		    }
                
	        		    break;
	        		}  //  end if (!MACIsLinked())
	        		
	        		if (AlreadyLostMacLink[i])
	        		     AlreadyLostMacLink[i] = FALSE;
	        		
	        		if (FirstTimeConnection[i])
	        		{
	        		   FirstTimeConnection[i] = FALSE;	
	        		   WaitTimer[i] = TickGet();
	        		}
	        		
	        		if(!TCPIsConnected(ServerSocket[i].Socket))
	        		{
	        		      if (ServerSocket[i].ValidConnection)
                    {
                       if (TickGet() - PeriodCheckTimer[i] > 18 * TICK_SECOND)
	        		          {
	        			            TCPClose(ServerSocket[i].Socket);
                             ServerSocket[i].ValidConnection = FALSE;
	        		              ServerSocket[i].TCPServerState = SM_HOME;
	        		          }
	        		      } 
	        		      break;
	        		}
              if (Listening_IP.Val != 0x0000ul) 
              { 
                     remoteSockInfo = TCPGetRemoteInfo(ServerSocket[i].Socket);
	        		       if  (remoteSockInfo->remote.IPAddr.Val != Listening_IP.Val) 
	        		       {
	        		              if (TickGet() - WaitTimer[i] > 18 * TICK_SECOND)
	        		              {
                                  ServerSocket[i].ValidConnection = FALSE;
	        		              }
	        		              break;
	        		       }
	        		       WaitTimer[i] = TickGet();
	        	  }
	        		wMaxGet = TCPIsGetReady(ServerSocket[i].Socket);// Get TCP RX FIFO byte count
	        		length = TCPGetArray(ServerSocket[i].Socket, SocketBuffer, 11);
	        		if (length == 0)
	        		{
                    if (ServerSocket[i].ValidConnection)
                    {
                       if (TickGet() - PeriodCheckTimer[i] > 18 * TICK_SECOND)
	        		          {
	        			            TCPClose(ServerSocket[i].Socket);
                            ServerSocket[i].ValidConnection = FALSE;
	        		              ServerSocket[i].TCPServerState = SM_HOME;
	        		          }
	        		      } 
	        		      break;				
	        		}
	        		else if (length < 0)
	        		{
	        		     TCPClose(ServerSocket[i].Socket);
                   ServerSocket[i].ValidConnection = FALSE;
	        		     ServerSocket[i].TCPServerState = SM_HOME;
	        		     break;
	        		}
	        	
	        		ServerSocket[i].ValidConnection = TRUE;	
	        		IsRxNewPacket = TRUE;
	        		PeriodCheckTimer[i] = TickGet();
	        		
	        		if (FirstTimesRev[i])
	        		{
	        		   GroupNum = SocketBuffer[0];
	        		   FirstTimesRev[i] = FALSE;
	        		}
	        		else 
	        		{
	        		   if (GroupNum == SocketBuffer[0])
	        		   {
                     TCPPutArray(ServerSocket[i].Socket, ReplyBuffer, 5);
                      break;
                 }
	        		   GroupNum = SocketBuffer[0];
	        		}
	        		
	        		SocketBuffer[length] = '\0';
	        		TCPPutArray(ServerSocket[i].Socket, ReplyBuffer, 4);
	        		if (IsRxNewPacket)
	                  return;
	        		break;
                
	        case SM_CLOSING:
	        		// Close the socket connection.
              TCPClose(ServerSocket[i].Socket);
	        		ServerSocket[i].TCPServerState = SM_HOME;
	        		break;
	       } //end switch

      }//end for(;;)

}



