/*********************************************************************
 *
 *  Berekely TCP server 
 *  supports 3 simultaneous connections.
 *
 *********************************************************************
 * FileName:        BerkeleyTCPServerDemo.c
 * Company:         Microchip Technology, Inc.
 * Processor:       PIC18, PIC24F, PIC24H, dsPIC30F, dsPIC33F, PIC32
 * Compiler:        Microchip C32 v1.05 or higher
 *					Microchip C30 v3.12 or higher
 *					Microchip C18 v3.30 or higher
 *					HI-TECH PICC-18 PRO 9.63PL2 or higher
 * Author               Date    	Comment
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Aseem Swalah         4/21/08  	Original
 ********************************************************************/
 
#include "TCPIPConfig.h" 


#include "TCPIP Stack/TCPIP.h"
#include "application.h"


#define MAX_CLIENT (3) // Maximum number of simultanous connections accepted by the server.

extern struct BSDSocket BSDSocketArray[];

/*********************************************************************
 * Function:        void BerkeleyTCPServerDemo(void)
 *
 * PreCondition:    Stack is initialized
 *
 * Input:           None
 *
 * Output:          None
 *
 * Side Effects:    None
 *
 * Overview:        None
 *
 * Note:            None
 ********************************************************************/
void BerkeleyTCPServer(void)
{
    static SOCKET bsdServerSocket;   
    static SOCKET ClientSock[MAX_CLIENT];
    //struct sockaddr_in addr;
    static struct sockaddr_in addr;
    struct sockaddr_in addRemote;
    int addrlen = sizeof(struct sockaddr_in);
    //char bfr[15];
    int length;
    int i;
    static BYTE GroupNum;
    static WORD FirstTimesRev = TRUE;
    static BYTE ReplyBuffer[] ={0x25, 0x06, 0x06, 0x06};
    static DWORD WaitTimer = 0;
    
    
    static enum
    {
	BSD_INIT =0,
        BSD_CREATE_SOCKET,
        BSD_BIND,
        BSD_LISTEN,
        BSD_OPERATION
    } BSDServerState = BSD_INIT;

    switch(BSDServerState)
    {

	 case BSD_INIT:
        	// Initialize all client socket handles so that we don't process 
        	// them in the BSD_OPERATION state
        	for(i = 0; i < MAX_CLIENT; i++)
        		ClientSock[i] = INVALID_SOCKET;
        		
        	BSDServerState = BSD_CREATE_SOCKET;
        	// No break needed
	    
        case BSD_CREATE_SOCKET:
            // Create a socket for this server to listen and accept connections on
            bsdServerSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
            if(bsdServerSocket == INVALID_SOCKET)
                return;
            
            BSDServerState = BSD_BIND;
            // No break needed

        case BSD_BIND:
            // Bind socket to a local port
            //addr.sin_port = PORTNUM;
            addr.sin_port = SocketPort;
            //addr.sin_port = 4012;
            addr.sin_addr.S_un.S_addr = IP_ADDR_ANY;
            if( bind( bsdServerSocket, (struct sockaddr*)&addr, addrlen ) == SOCKET_ERROR )
                return;
            
            BSDServerState = BSD_LISTEN;

            // No break needed
         
      case BSD_LISTEN:
           if(listen(bsdServerSocket, MAX_CLIENT) == 0)
	            BSDServerState = BSD_OPERATION;
         
      case BSD_OPERATION:
            if (ServerSocket.IsBuildSocket) 
            {
                ServerSocket.IsBuildSocket = FALSE;
                ServerSocket.ValidConnection = FALSE;
                
                for(i=0; i<BSD_SOCKET_COUNT; i++)
                {
                    closesocket(BSDSocketArray[i].SocketID);	
                    //BSDSocketArray[i].isServer = FALSE;
                    //BSDSocketArray[i].SocketID = INVALID_SOCKET;
		                //BSDSocketArray[i].bsdState = SKT_CLOSED;
		                //BSDSocketArray[i].SocketType = SOCK_STREAM;
                }
                
                BSDServerState = BSD_INIT;
                
                //BerkeleySocketInit();
                //closesocket( bsdServerSocket );
                //TCPClose(bsdServerSocket);
                
 
                break;		
            } 

            for(i=0; i<MAX_CLIENT; i++)
            {
	              // Accept any pending connection requests, assuming we have a place to store the socket descriptor
                if(ClientSock[i] == INVALID_SOCKET)
                {
                      ClientSock[i] = accept(bsdServerSocket, (struct sockaddr*)&addRemote, &addrlen);
                }
                
                // If this socket is not connected then no need to process anything
                if(ClientSock[i] == INVALID_SOCKET)
                {
                	ServerSocket.ValidConnection = FALSE;
                	continue;
                }
                	
                //IsConnectedRecv = TRUE;
                	
	               // For all connected sockets, receive and send back the data
                length = recv( ClientSock[i], (char*)SocketBuffer, 11, 0);
                
                if (length > 0)
                {
                	  ServerSocket.ValidConnection = TRUE;
                	  if (FirstTimesRev)
			              {
			                 GroupNum = 	SocketBuffer[0];
			                 FirstTimesRev = FALSE;
			              }
			              else 
			              {
			                 if (	GroupNum == SocketBuffer[0])
			                 {
                            SocketBuffer[length] = '\0';
                            send(ClientSock[i], (char*)ReplyBuffer, 4, 0);
                            WaitTimer = TickGet();
                            continue;
                       }
			                 GroupNum = SocketBuffer[0];
			              }
			              
			              if (SocketBuffer[0] >= 0x30 && SocketBuffer[0] <= 0x3f)
			              {
			                  ServerSocket.NewEventCome = TRUE;
		                }
		                      
                    SocketBuffer[length] = '\0';
                    send(ClientSock[i], (char*)ReplyBuffer, 4, 0);
                    
                    WaitTimer = TickGet();
                    
                }
                     
                else if( length < 0 )
                {
                    closesocket( ClientSock[i] );
                    ClientSock[i] = INVALID_SOCKET;
                    ServerSocket.ValidConnection = FALSE;
                }
                else 
                {
                   if (TickGet() - WaitTimer > 20 * TICK_SECOND)
                   {	
                        ServerSocket.ValidConnection = FALSE;
                        closesocket( ClientSock[i] );
                        ClientSock[i] = INVALID_SOCKET;
                   }
                	
                }
            }
            break;
         
        default:
            return;
    }
    return;
}



