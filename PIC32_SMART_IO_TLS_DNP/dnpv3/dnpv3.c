/*********************************************************************
 *
 *   DNPv300 Over TCP/IP For RLH Smart Device Platform
 *   
 *
 *********************************************************************
 * FileName:        dnpv3.c
 * Dependencies:    dnpv3.h
 * Processor:       PIC32 etc Bit32 CPU
 * Compiler:        Microchip C30 v3.36 or higher
 * Company:         RLH Indursties, Inc.
 *
 *
 * Author               Date                   Comment
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Frank K. Yang	10/1/2016 	     
 ********************************************************************/
 
#include "dnpv3.h"
#include "application.h"

extern void   WriteUTC2RTC(DWORD mdwSNTPSeconds); ///This function is in SNTP.c

/*************************************************************************************/
//  Function:
//    BYTE GetFuncByte(BYTE ctrl)
//
//  Description:
//     none
//
//  Remarks:
//    None
/*************************************************************************************/
BYTE GetFuncByte(BYTE ctrl) 
{
   return ctrl &  MASK_FUNC;
}

/*************************************************************************************/
//  Function:
//    bool IsFromMaster(BYTE ctrl) 
//
//  Description:
//     none
//
//  Remarks:
//    None
/*************************************************************************************/
bool IsFromMaster(BYTE ctrl) 
{
    return (ctrl & MASK_DIR) != 0;
}

/*************************************************************************************/
//  Function:
//    bool IsPriToSec(BYTE ctrl) 
//
//  Description:
//     none
//
//  Remarks:
//    None
/*************************************************************************************/
bool IsPriToSec(BYTE ctrl)
{
    return (ctrl & MASK_PRM) != 0;
}

/*************************************************************************************/
//  Function:
//    bool IsFcbSet(BYTE ctrl) 
//
//  Description:
//     none
//
//  Remarks:
//    None
/*************************************************************************************/
bool IsFcbSet(BYTE ctrl) 
{
    return (ctrl & MASK_FCB) != 0;
}

/*************************************************************************************/
//  Function:
//    bool IsFcvDfcSet(BYTE ctrl) 
//
//  Description:
//     none
//
//  Remarks:
//    None
/*************************************************************************************/	
bool IsFcvDfcSet(BYTE ctrl)
{
    return (ctrl & MASK_FCV) != 0;
}

/*************************************************************************************/
//  Function:
//    bool ValidLength(BYTE aLength)
//
//  Description:
//     none
//
//  Remarks:
//    None
/*************************************************************************************/
bool ValidLength(BYTE aLength) 
{
	return aLength > 4;
}

/*************************************************************************************/
//  Function:
//    bool IsFcvDfcSet(BYTE ctrl)
//
//  Description:
//     none
//
//  Remarks:
//    None
/*************************************************************************************/
bool IsFcvDfcSet(BYTE ctrl)
{
    return (ctrl & MASK_FCV) != 0;
}

/*************************************************************************************/
//  Function:
//    bool IsFcbSet(BYTE ctrl)
//
//  Description:
//     none
//
//  Remarks:
//    None
/*************************************************************************************/
bool IsFcbSet(BYTE ctrl) 
{
    return (ctrl & MASK_FCB) != 0;
}

/*************************************************************************************/
//  Function:
//    void DNP_Init(void)
//
//  Description:
//     Initialize the struct of My_DNP_bufptr which control the whole DNPv3
//
//  Remarks:
//    None
/*************************************************************************************/
bool DNPv3_Init(void)  
{  
        DNPBUF *pdnp; 
         
        pdnp = My_DNP_bufptr;
          
        memset(pdnp, 0, sizeof(DNPBUF));   //清0 
        
        pdnp.ASDUFunc  = AP_RESPONSE_CODE;  
        pdnp.A_IInWord = IIN_DEVICE_RESTART;  //本地内部状态 
            
        pdnp.DIR = 0;   // set it as secondary station
        pdnp.LocalAddr  = dnpCtr.sadr;  
        pdnp.RemoteAddr = dnpCtr.dadr;  
        
        gmRunPort.bufpos = 0;
        gmRunPort.buflen = 0;
        
        gmRunPort.bufdata = (BYTE *)(malloc((size_t)DNP_LINK_LAYER_LEN));
        
        if (gmRunPort.bufdata ==NULL)
            return 0;
        
        My_DNP_bufptr.L_SendBuf = (BYTE *)(malloc((size_t)DNP_LINK_LAYER_LEN));
           
        if (My_DNP_bufptr.L_SendBuf==NULL)
            return 0;
        
        My_DNP_bufptr.APDUSendBuf = (BYTE *)(malloc((size_t)DNP_APDU_LEN))
        if (My_DNP_bufptr.APDUSendBuf==NULL)
            return 0;
            
        My_DNP_bufptr.APDURecvBuf = (BYTE *)(malloc((size_t)DNP_APDU_LEN));
        
        if (My_DNP_bufptr.APDURecvBuf==NULL)
            return 0;
            
        My_DNP_bufptr.ASDUBuf = (BYTE *)(malloc((size_t)DNP_ASDU_LEN));
        
        if (My_DNP_bufptr.ASDUBuf==NULL)
            return 0;
            
        My_DNP_bufptr.A_YKBuf = (BYTE *)(malloc((size_t)80));
        
        if (My_DNP_bufptr.A_YKBuf==NULL)
            return 0;
            
        return 1;
} 


void DNPv3FreeDynAllocMem(void)
{
	
    if (gmRunPort.bufdata ==NULL)
    {
        free(gmRunPort.bufdata);
        gmRunPort.bufdata = NULL;
        gmRunPort.buflen = 0;
        gmRunPort.bufpos = 0;
    }
    	
    if (My_DNP_bufptr.L_SendBuf==NULL)
    {
    	free(My_DNP_bufptr.L_SendBuf);
        My_DNP_bufptr.L_SendBuf = NULL;
        My_DNP_bufptr.L_SendLen = 0;
    }
    
    if (My_DNP_bufptr.APDUSendBuf != NULL)
    {
    	free(My_DNP_bufptr.APDUSendBuf);
    	My_DNP_bufptr.APDUSendBuf = NULL;
    	My_DNP_bufptr.APDUSendLen = 0;
    }
    
    if (My_DNP_bufptr.APDURecvBuf==NULL)
    {
    	free(My_DNP_bufptr.APDURecvBuf);
    	My_DNP_bufptr.APDURecvBuf = NULL;
    	My_DNP_bufptr.APDURecvLen = 0;
    }
    
    if (My_DNP_bufptr.ASDUBuf==NULL)
    {
    	free(My_DNP_bufptr.ASDUBuf);
    	My_DNP_bufptr.ASDUBuf = NULL;
    	My_DNP_bufptr.ASDULen = 0;
    }
    
    if (My_DNP_bufptr.A_YKBuf !NULL)
    {
    	free(My_DNP_bufptr.A_YKBuf);
    	My_DNP_bufptr.A_YKBuf = NULL ;
    }
}

/*************************************************************************************/
//  Function:
//    void DNP_ReSendLink(void)
//
//  Description:
//     re-send the data which is in the My_DNP_bufptr.L_SendBuf
//
//  Remarks:
//    None
/*************************************************************************************/
void DNP_ReSendLink(void)  
{  
     DNPBUF  *pdnp;  
     
     pdnp = My_DNP_bufptr; 
     
     if(pdnp.L_SendLen >= 10) 
     {
         Write_DNPv3_ETH(pdnp.L_SendBuf, pdnp.L_SendLen); 
     }
}  



/*************************************************************************************/
//  Function:
//    int DNP_LinkSend(BYTE dlFunc,BYTE dlPrm,BYTE *trdata,size_t trlen)  
//
//  Description:
//     Building Data Link layer frame and send it out  DNP链路发送数据 
//
//  Parameters: 
//        dlFunc -- Data Link Layer Function
//        dlPrm  -- Data Link Layer Primary/Secondary
//        trdata -- pointer to transport layer data
//        trlen  -- the length of transport layer data
//  Remarks:
//    None
/*************************************************************************************/
int DNP_LinkSend(BYTE dlFunc, BYTE dlPrm, BYTE *trdata, size_t trlen)  
{  
    BYTE     wait_ack=0;  

    DNPBUF   *pdnp; 
    
    DNP_LPDU lpdu;  
    
    BYTE     *Res,*Des;
    
    WORD     i, block, resbytes, crc; 
    
    size_t   Len=0;
    
    pdnp = My_DNP_bufptr;  
    
    lpdu.h05 = DNP_SYSNC1;    //0x05  
    lpdu.h64 = DNP_SYSNC2;    //0x64
    
    if(pdnp.DIR==0 && dlFunc==FUNC_USER_DATA)
    { 
         dlFunc = FUNC_UNACK_DATA; //HARRIS 不愿意应答链路 
    }
     
    lpdu.hctrl  = (pdnp.DIR?bDIR:0x00)|(dlPrm?bPRM:0x00)|dlFunc; 
     
    lpdu.hdes_l = dnpCtr.dadr & 0xff;  
      
    lpdu.hdes_h = (dnpCtr.dadr>>8) & 0xff; 
       
    lpdu.hsrc_l = dnpCtr.sadr & 0xff; 
      
    lpdu.hsrc_h = (dnpCtr.sadr>>8) & 0xff; 
     
    if(dlPrm)  
    {     
        if(dlFunc==FUNC_RESET_DL || dlFunc==FUNC_RESET_APP)  
        {
                wait_ack = 1;  
        }
        else if(dlFunc==FUNC_TST_DLST || dlFunc==FUNC_USER_DATA)  
        {  
        	wait_ack = 1;  
                lpdu.hctrl |= bFCV | (pdnp.L_SendFcb?bFCB:0x00);  
        }  
    }   
    else  
    {     
        lpdu.hctrl |= (pdnp.L_SendDfc? bDFC:0x00);  
    }  
    if(trdata!=NULL && trlen>0 && trlen <= DNP_TRAN_LAYER_LEN)//帧长字节数越界判别  
    {
         lpdu.hlen = 5 + trlen;  
    }
    else  //No application data
    { 
    	  lpdu.hlen=5; 
    	  trlen=0;   
    }   
      
   //生成CRC码  
    Res = trdata;  
    Des = (BYTE*)&lpdu;  
      
    AddCRC(&Des[Len],8);
    
    Len += 10; 
       
    if(trlen>0)  
    {  
        block = trlen / 16;  
        resbytes = trlen % 16;  
        for(i=0; i<block; i++)  
        { 
             memmove(&Des[Len], Res, 16);
             AddCRC(&Des[Len],16);  
              
             Len += 18;   
             Res += 16;  
        }  
        if(resbytes)  
        { 
             memmove(&Des[Len],Res,resbytes); 
             AddCRC(&Des[Len],resbytes); 
              
             Len += resbytes;
             Len +=2;  
        }  
    }  
    if(wait_ack)//需要等待确认,将发送的数据送到 L_SendBuf中,以备重发 
    { 
         memmove(pdnp.L_SendBuf, Des, Len);  
         pdnp.L_SendLen = Len;  
         pdnp.L_Status  = LST_WAIT;//等待确认状态    
    }  
      
    Write_DNPv3_ETH(Des, Len);  //直接加一个控制结构，然后在server里面直接将Buffer内容发出去  
    return Len;      
}

/*************************************************************************************/
//  Function:
//    WORD DNP_GetIIns(void)
//
//  Description:
//     Get Internal Indications
//  Remarks:
//     none
/*************************************************************************************/
WORD DNP_GetIIns(void)  
{     
     DNPBUF   *pdnp;   
   
     pdnp = My_DNP_bufptr; 
       
     if(dnpCtr.class60_ready)
     {
            pdnp.A_IInWord |= IIN_CLASS1_EVENTS; 
            dnpCtr.class60_ready = FALSE;   // set "TRUE" in main.c "DNPv3ReportIOStatus()" 
     }
     else      
            pdnp.A_IInWord &= ~IIN_CLASS1_EVENTS;  
       
    if(dnpCtr.localControl)
          pdnp.A_IInWord |= IIN_LOCAL_CONTROL;  
    else  
          pdnp.A_IInWord &= ~IIN_LOCAL_CONTROL;  
    
    return pdnp.A_IInWord; 
}


/*************************************************************************************/
//  Function:
//    int DNP_Fill_APDU(BYTE aFir,BYTE aFin,BYTE aFunc,BYTE *pAsdu, WORD Len)
//
//  Description:
//     Building the Application layer header (为应用层填写报文头信息)
//
//  Parameters: 
//        aFir  -- Is the first fragment of a complete application message?(1: Yes; 0:No)
//        aFin  -- Is the final fragment of a complete application message?(1: Yes; 0:No)
//        aFun  -- Application layer Function
//        pAsdu -- Application data
//        Len   -- Application data length
//  Remarks:
//    None
/*************************************************************************************/  
int DNP_Fill_APDU(BYTE aFir, BYTE aFin, BYTE aFunc, BYTE *pAsdu, WORD Len)  
{   

  DNPBUF       *pdnp;   
  DNP_ALAYER   *papp;  
  size_t        aLen=0;  
  
  pdnp = My_DNP_bufptr;
  
  if(pdnp.A_SendBufST != AST_DONE && pdnp.A_SendBufST != AST_EMPTY )
       return 0; 
        
  papp = (DNP_ALAYER *)&pdnp.APDUSendBuf[0]; 
  
  //papp = (DNP_ALAYER *)pdnp.APDUSendBuf; 
   
  papp->AC = 0; 
   
  //非请求响应的应用数据要求应用层确认(主动上送的数据)      
  //aFunc=AP_UNSOLICITED_CODE   130
  //非请响应  
  if(aFunc == AP_UNSOLICITED_CODE)  
  {    
      if(aFir)    
      {   
      	  pdnp.A_SendSeq2 = 16;  
          papp.AC |= aFIR;    
      }   
      if(aFin) 
      {
          papp.AC |=aFIN;    
      }
      papp.AC |= pdnp.A_SendSeq2;  
      papp.AC |= aCON;                 //need confirm
      pdnp.A_SendSeq2 = (pdnp.A_SendSeq2 + 1) % 16 + 16;  
  }  
  else   
  {  
     if(aFir)    
      {   
      	  pdnp.A_SendSeq1 = 0;  
          papp.AC |= aFIR;    
      }   
      if(aFin) 
           papp.AC |= aFIN;    
        
      if(pdnp.DIR == 0)
           papp.AC |= pdnp.A_RecvSeq1; //发送序列号等于接收序列号 HARRIS   
      else  
           papp.AC |= pdnp.A_SendSeq1; 
            
      pdnp.A_SendSeq1 = (pdnp.A_SendSeq1 + 1) % 16;  
  } 
   
  papp.FC = aFunc;  
    
  aLen = 2;
    
  if(pdnp.DIR == 0)   //This is from outstation
  {   
         DNP_GetIIns();  
         papp.aData[0] = pdnp.A_IInWord & 0xff;  
         papp.aData[1] = (pdnp.A_IInWord>>8) & 0xff;  
         aLen += 2;   
  } 
   
  pdnp.APDUSendLen = aLen; 
   
  if(pAsdu!=NULL && Len>0)  //Application Data
  {
      memmove(&pdnp.APDUSendBuf[aLen], pAsdu, Len);  
      pdnp.APDUSendLen += Len;  
  }  
  pdnp.APDUSendPos = 0;  
  pdnp.A_SendBufST = AST_READY;  
  return 1;  
}  


/*************************************************************************************/
//  Function:
//    void  DNP_aSend(void)
//
//  Description:
//      将应用层发送缓存区中数据发送一帧  
//  Remarks:
//    None
/*************************************************************************************/ 
void DNP_aSend(void)   
{     
  DNPBUF     *pdnp;
     
  DNP_ALAYER *papp;
    
  DNP_TLAYER  trdata;
    
  size_t      datalen = 0;  
  
  BYTE        aFir,aFin; 
  
  pdnp = My_DNP_bufptr;
  
  papp = (DNP_ALAYER *)pdnp.APDUSendBuf;
  
  if(pdnp.A_SendBufST == AST_WAITACK)  
  {   
        pdnp.A_DelayCon++;   
        if(pdnp.A_DelayCon < ATI_DELAYCON)  //延时未到 
             return ; 
        //重新发送  
        pdnp.A_DelayCon = 0;   
        pdnp.APDUSendPos = 0;  
        pdnp.A_SendBufST = AST_READY;  
  }  
  pdnp.A_DelayCon = 0;  
  //若当前无所发送的应用分段(APDU已发送完毕), 则从应用服务数据ASDU中重新装入新的应用分段,传给应用层APDU  
  if(pdnp.A_SendBufST==AST_EMPTY || pdnp.A_SendBufST==AST_DONE )  
  {    
         
       if(pdnp.ASDUFilled && pdnp.ASDULen>0 && pdnp.ASDUPos< pdnp.ASDULen)  
       {     
       	     aFir = 0;
       	     aFin = 0;  
             if(pdnp.ASDUPos==0)  //应用层第一分段  
                  aFir = 1;
                  
             datalen = pdnp.ASDULen - pdnp.ASDUPos;  
             datalen = MIN(datalen, DNP_APDU_LEN - 4);
                
             if(pdnp.ASDUPos+datalen >= pdnp.ASDULen)  
             { 
             	   aFin = 1;  
             }  
             if(DNP_Fill_APDU(aFir,aFin,pdnp.ASDUFunc, &pdnp.ASDUBuf[pdnp.ASDUPos],datalen))  
             { 
             	   pdnp.ASDUPos += datalen;  
                   pdnp.A_SendBufST = AST_READY;  
             }  
             if(pdnp.ASDUPos >= pdnp.ASDULen)  
             { 
                   pdnp.ASDUPos = 0;  
                   pdnp.ASDULen = 0;  
                   pdnp.ASDUFilled = 0;    
             }  
        }  
  }  
       
  if(pdnp.APDUSendLen==0                   || 
     pdnp.APDUSendPos >= pdnp.APDUSendLen ||   
     (pdnp.A_SendBufST!=AST_READY && pdnp.A_SendBufST!=AST_DOING)
    )  
   {  
         return ;  //当前无所发送的应用分段(APDU已发送完毕)  
   }  
  //将APDU组合一帧向链路发送 ///////////////////////////////////////////////////////////////////   
  if(pdnp.APDUSendPos==0)  //该应用分段的第一帧  
  {  
         pdnp.T_SendSeq=0;  
         trdata.TH |=tFIR;  
  } 
   
  datalen = pdnp.APDUSendLen - pdnp.APDUSendPos;//需要发送的字节数  
  datalen = MIN(datalen, DNP_TRAN_LAYER_LEN-1); //no TH   
  
  memmove(trdata.tData, &pdnp.APDUSendBuf[pdnp.APDUSendPos], datalen);  
  pdnp.APDUSendPos += datalen;  
  datalen++;  //TH  
    
  if(pdnp.APDUSendPos >= pdnp.APDUSendLen) //该应用分段的最后一帧  
  {  
          trdata.TH |= tFIN;  
          if(APCON(papp.AC)) //need confirm 
          {
           	pdnp.A_SendBufST = AST_WAITACK;//等待确认  
                pdnp.APDUSendPos = 0;  
          }   
          else  
          { 
           	pdnp.A_SendBufST = AST_DONE;  //发送完毕    
                pdnp.APDUSendPos = 0;   
          }  
  }  
  trdata.TH |= pdnp.T_SendSeq;  
  pdnp.T_SendSeq = (pdnp.T_SendSeq + 1) % 64;  
    
  DNP_LinkSend(FUNC_USER_DATA, PRIMARY, (BYTE*)&trdata, datalen);  
} 

/*************************************************************************************/
//  Function:
//    void DNP_Respond_APCI(void)
//
//  Description:
//    
//  Remarks:
//    None
/*************************************************************************************/
void DNP_Respond_APCI(void)  
{  
    if(DNP_Fill_APDU(FIR_FIRST_FRAGMENT, FIN_LAST_FRAGMENT, AP_RESPONSE_CODE, NULL, 0))
    {  
       DNP_aSend(); 
    }
}  

/*************************************************************************************/
//  Function:
//    void DNP_Confirm_APCI(void)
//
//  Description:
//    
//  Remarks:
//    None
/*************************************************************************************/
void DNP_Confirm_APCI(void)  
{  
    if(DNP_Fill_APDU(FIR_FIRST_FRAGMENT, FIN_LAST_FRAGMENT, AP_CONFIRM_CODE, NULL, 0)) 
    { 
       DNP_aSend();  
    }
}  


/*************************************************************************************/
//  Function:
//    void DNP_ACK(void)
//
//  Description:
//    This routine fill FC_SEC_ACK as SECONDARY to link layer, and send it out.
//    //正确接收数据
//  Precondition:
//     None
/*************************************************************************************/
void DNP_ACK(void)  
{  
     DNP_LinkSend(FC_SEC_ACK, SECONDARY,NULL,0);    
} 


/*************************************************************************************/
//  Function:
//    void DNP_NACK(void)
//
//  Description:
//    This routine fill FC_SEC_NACK as SECONDARY to link layer, and send it out.
//    //信息未收到，链路忙
//  Precondition:
//     None
//
/*************************************************************************************/
void DNP_NACK(void)  
{  
     DNP_LinkSend(FC_SEC_NACK, SECONDARY,NULL,0);    
}  


/*************************************************************************************/
//  Function:
//    void DNP_Respond_LST(void)
//
//  Description:
//    This routine fill FC_SEC_LINK_STATUS as SECONDARY to link layer, and send it out.
//    //响应链路状态
//  Precondition:
//     None
//
/*************************************************************************************/
void DNP_Respond_LST(void)  
{  
     DNP_LinkSend(FC_SEC_LINK_STATUS, SECONDARY, NULL,0);  
} 
 

/*************************************************************************************/
//  Function:
//    void DNP_ResetDlk(void)  
//
//  Description:
//    This routine fill FUNC_RESET_DL as SECONDARY to link layer, and send it out, Meanwhile reset the
//    My_DNP_bufptr struct.
//    //重启远方链路 
//  Precondition:
//     None
/*************************************************************************************/    
void DNP_ResetDlk(void)  
{  
  DNPBUF *pdnp;
  
  pdnp = My_DNP_bufptr; 
   
  pdnp.L_SendFcb = 1;  
  pdnp.L_RecvFcb = 0;  
  pdnp.L_SendDfc = 0;  
  pdnp.L_RecvDfc = 0;  
    
  DNP_LinkSend(FUNC_RESET_DL, PRIMARY, NULL,0);    
    
}  

/*************************************************************************************/
//  Function:
//    void DNP_AckReset(void)   
//
//  Description:
//    This routine fill FUNC_RESET_DL as SECONDARY to link layer, and send it out, Meanwhile reset the
//    My_DNP_bufptr struct.
//    //重启远方链路 
//  Precondition:
//     None
/*************************************************************************************/      
void DNP_AckReset(void)  
{  
   DNPBUF *pdnp;
   
   pdnp = My_DNP_bufptr; 
    
   pdnp.L_SendFcb=1;  
   pdnp.L_RecvFcb=0;  
   pdnp.L_RecvDfc=0;  
     
   DNP_ACK();   
      
}



/*************************************************************************************/
//  Function:
//    void DNP_RTU_PROCESS_DLINKPacket(DNP_LPDU *lpdu,int datalen)     
//
//  Description:
//      DNP RTU Process incoming data link layer data 
//
//  Parameters:
//      lpdu    -- pointer to Linker layer data
//      datalen -- length of the linker data
//  Remarks:
//      none
/*************************************************************************************/  
void DNP_RTU_PROCESS_DLINKPacket(DNP_LPDU *lpdu, int datalen)  
{  
     DNPBUF      *pdnp;
     DNP_TLAYER  trdata;  
     size_t      trlen; 
                        
    
     pdnp = My_DNP_bufptr;
       
     BYTE   Func;
     BYTE   Fcb; 
     BYTE   Dfc;  
     
     Func = GetFuncByte(lpdu.hctrl);
       
     Fcb  = IsFcbSet(lpdu.hctrl);  //The frame count bit
     
     Dfc  = IsFcvDfcSet(lpdu.hctrl);   //Data flow control bit
     
     if (!IsCorrectCRC(gmRunPort.bufdata, 8))  //gmRunPort is gloable variable
         return;
     
     if (!ValidLength(lpdu.hlen))  //if the message length is less than 5
         return;
        
     if(lpdu.hsrc_l + lpdu.hsrc_h*256 != dnpCtr.sadr)  //check Link layer address
         return;   
       
     if(!IsFromMaster(lpdu.hctrl))
         return; 
          
     if(!IsPriToSec(lpdu.hctrl))  //From outstation confirm/response;   PRM = 0 frame from secondary (responding station)              
     {     
              
         if(Func == FC_SEC_ACK  && !Dfc)      //Data flow control(Dfc) bit
         {  
         	//The frame count bit(FCB) toggles for each successful SEND-CONFIRM service
         	pdnp.L_SendFcb = !pdnp.L_SendFcb;   
                pdnp.L_Status  = LST_ONLINE;   
         }              
         else if(Func == FC_SEC_LINK_STATUS && !Dfc)
         {
                 pdnp.L_Status  = LST_ONLINE;  
         }
         else if(Func == FC_SEC_NACK)    
         {  
                 DNP_ResetDlk();  //Reset link 
         }  
         else  
         {     
                 pdnp.L_Status = LST_BUSY; //需要重发(忙)    
         }
             
     }  
     else     //命令帧  primary -->secondary;   PRM = 1: frame from primary(initiating station)  
     {     
         if(Dfc && (Func==FC_PRI_TEST_LINK_STATES || Func==FC_PRI_CONFIRMED_USER_DATA))  
         {   //Test FCV
                pdnp.L_RecvFcb = !pdnp.L_RecvFcb;//!Fcb; The frame count bit(FCB) toggles for each successful SEND-CONFIRM service   
                if(Fcb != pdnp.L_RecvFcb)  
                {   
                    DNP_NACK();  
                    return ;  
                }  
         }  
         switch(Func)  
         {    
                case FC_PRI_RESET_LINK_STATES: //对方要求链路重启  
                case FC_PRI_RESET_APP_STATES:  //对方要求应用重启
                     DNP_AckReset();  
                     pdnp.L_Status = LST_ONLINE; //强行设置状态为正常      
                     break;
                       
                case FC_PRI_REQUEST_LINK_STATUS: //Primary request link status 
                     DNP_Respond_LST();  
                     break;  
                     
                case FC_PRI_TEST_LINK_STATES:      //对方测试链路  
                     DNP_ACK();       //肯定应答 (忽略DFC=1)DNP_NACK(gmRunPort)  
                     break; 
                      
                case FC_PRI_UNCONFIRMED_USER_DATA://不确认的用户数据  
                     {  
                        trdata.tdata = (BYTE *)(malloc((size_t)DNP_TRAN_LAYER_LEN)) 
                        if(trdata.tdata == NULL) 
                             return -1;
                        
                        trlen = DNP_GetLinkLayerData(lpdu.data, datalen-10, &trdata);
                          
                        if(trlen>0)
                        {
                           DNP_GetTransLayerData(&trdata,trlen);  
                        }
                        free(trdata.tdata);
                        trdata.tdata = NULL;    
                     }   
                     break; 
                      
                case FC_PRI_CONFIRMED_USER_DATA:   
                     if(pdnp.L_Status == LST_ONLINE)  
                     {   
                          
                          trdata.tdata = (BYTE *)(malloc((size_t)DNP_TRAN_LAYER_LEN)) 
                           
                          if(trdata.tdata == NULL) 
                             return -1;  

                          trlen = DNP_GetLinkLayerData(lpdu.data,datalen-10,&trdata);  
                          if(trlen == 0)  //如果应用数据长度为0，发出否定应答
                          {    
                              pdnp.L_SendDfc = 1;  
                              DNP_NACK();  //否定应答      
                          }  
                          else if(trlen > 0)  
                          {  
                             pdnp.L_SendDfc = 0;  
                             DNP_ACK();  //肯定确认      
                             DNP_GetTransLayerData(&trdata,trlen);  
                          }
                          free(trdata.tdata);  
                          trdata.tdata = NULL; 
                     }  
                     break; 
                default:
                     break; 
         }  
    }   //end of " else  命令帧  "
} 




/*************************************************************************************/
//  Function:
//    int DNP_AppDataLen(BYTE Len)    
//
//  Description:
//      calculate the length of application data
//  Parameters:
//      Len: data length
//  Remarks:
//      The length returned is the application layer data plus the CRC
/*************************************************************************************/ 
int DNP_AppDataLen(BYTE Len)  
{  
   BYTE   Blocks;  
   BYTE   Res; 
   
   Blocks = Len/16;  
   Res = Len % 16; 
   return MIN(Blocks*18 + Res + 2*(Res!=0), DNP_LINK_LAYER_BLOCK_BYTES);  
  
}  
  
  
/*************************************************************************************/
//  Function:
//    int DNP_GetLinkLayerData(BYTE *buf, size_t buflen, DNP_TLAYER *ptrdata)   
//
//  Description:
//      链路层数据区报文处理(除去CRC)
//  Parameters:
//      buf: point to Link layer Buffer
//      buflen:  Link layer data length
//      ptrdata: Point to Transport layer
//  Remarks:
//      将链路层数据*buf去掉CRC后，送入到传输层DNP_TLAYER
/*************************************************************************************/
int DNP_GetLinkLayerData(BYTE *buf, size_t buflen, DNP_TLAYER *ptrdata)  
{  
      DNPBUF     *pdnp;
      size_t     datalen; 
       
        
      BYTE       *data =(BYTE*)ptrdata; //传输层数据区报文(已除去CRC)
      size_t     block; 
      short      i, res;
      
      pdnp = My_DNP_bufptr; 
      
      block = buflen/18;
      
      res = buflen%18;
      
      datalen = 0;
        
      if(buflen<5 || buflen > DNP_LINK_LAYER_BLOCK_BYTES)
            return -1;   //TH[1]+AC[1]+AFUNC[1]+CRC[2]=5 越界判别
              
      for(i=0; i<block; i++)  
      {    
           if (!IsCorrectCRC(buf, 16))
              return -1;
             
           memmove(data, buf,16);  
           data    += 16;  
           buf     += 18;  
           datalen += 16;  
      }  
      if(res>0)  
      {  
           if(res<=2)
           {
              return 0;  //格式错误  
           }
           
           if (!IsCorrectCRC(buf,res))
                return -1;
           
           memmove(data, buf, res-2);
             
           datalen += res-2;  
      }  
      return datalen;    
}   


/*************************************************************************************/
//  Function:
//    int DNP_GetTransLayerData(DNP_TLAYER *ptrdata,int trlen)  
//
//  Description:
//    This routine gets transport layer data.
//    取传输层数据 
//  Precondition:
//     None
//
//  Parameters:
//    ptrdata  --> point to Transport Layer data; 
//    trlen    --> data length
//  Returns:
//    no error return 1;
//    error    return 0;
//  Remarks:
//    None
/*************************************************************************************/    
int DNP_GetTransLayerData(DNP_TLAYER *ptrdata,int trlen)  
{  
      DNPBUF     *pdnp;   
      BYTE       *data = (BYTE*)&ptrdata->tData[0];   
      int        datalen = trlen - 1;  
      //可以在此保存多个传输帧  
      //传输层处理(将应用数据置入应用层接收缓存区中)  
      pdnp = My_DNP_bufptr;
      
      
      if(pdnp.A_RecvBufST != AST_EMPTY && pdnp.A_RecvBufST != AST_DONE) //上一个应用分段未处理  
      {  
            return 0;                 //进程忙,要求重新发送  
      }  
       
      if(THFIR(ptrdata->TH))   //首帧  
      {  
            pdnp.T_RecvSeq = THSEQ(ptrdata->TH); //(THSEQ(trdata.TH) +1)%64; 取frame sequence number.  
            pdnp.APDURecvPos = 0;  
            pdnp.APDURecvLen = 0;  
      }  
      else  
      {   
          if( pdnp.T_RecvSeq != THSEQ(ptrdata->TH))
               return 0; //传输序列号错误  
      }
        
      if(pdnp.APDURecvPos+datalen < DNP_APDU_LEN)  
      {  
              memmove(&pdnp.APDURecvBuf[pdnp.APDURecvPos], data, datalen);  
              pdnp.APDURecvPos += datalen;  
              pdnp.APDURecvLen = pdnp.APDURecvPos;  
              pdnp.A_RecvBufST = AST_DOING; //正在拚接应用分段  
      }  
      if(THFIN(ptrdata->TH))   //最后一帧, and respond to the sender  
       {    //应用分段处理  
              pdnp.A_RecvBufST = AST_READY; //应用分段接收完毕   
              DNP_Respond_AppLayer();  
              pdnp.A_RecvBufST = AST_EMPTY;  //暂一次性且即时处理应用分段/ 也可以异步处理缓存的应用分段   
              return 1;      
       }
         
      pdnp.T_RecvSeq = (pdnp.T_RecvSeq +1) % 64;         
                  
      return 1;  
}  




/*************************************************************************************/
//  Function:
//    void DNP_RTU_Send_Frame(void)   
//
//  Description:
//    快速定时扫描或响应接收报文时应调用该模块
//
//  Precondition:
//     None
//  Remarks:
//    None
/*************************************************************************************/  
void DNP_RTU_Send_Frame(void)  
{  
     DNPBUF *pdnp; 
     
     pdnp = My_DNP_bufptr; 
  
     switch(pdnp.L_Status)  
      {  
        case  LST_OFFLINE:  
              if(pdnp.A_IInWord & IIN_DEVICE_RESTART)  
              {  
                  if(pdnp.L_DelayWait%(LTI_DELAYCON*10)==0)  
                  {
                  	DNP_ResetDlk();  
                        pdnp.L_DelayWait = 0;   
                  }  
                  pdnp.L_DelayWait++;  
              }  
              break; 
                
        case  LST_WAIT:  
        case  LST_BUSY:  
              pdnp.L_DelayWait++;  
              if(pdnp.L_DelayWait> LTI_DELAYCON)  
              {    
                   DNP_ReSendLink();  
                    
                   pdnp.L_DelayWait = 0;   
                     
                   pdnp.L_ReSendCnt++;
                     
                   if(pdnp.L_ReSendCnt>3)  
                   {
                   	pdnp.L_ReSendCnt = 0;  
                        pdnp.L_DelayWait = 0;  
                        pdnp.L_Status = LST_OFFLINE;  
                       // break;  
                   }  
              }  
              break;
                 
        case  LST_ONLINE:  
               pdnp.L_DelayWait = 0;  
               pdnp.L_ReSendCnt = 0;    
              //if(pdnp.A_RecvBufST==AST_READY)  
              // DNP_RESPOND_APPLAYER(gmRunPort,pBuf); //处理尚未响应的应用请求 (在独立任务线程中不存在未响应的应用数据,故可注释)  
              //发送非请求响应数据   
                
              if(pdnp.A_Cnt%30000==0)  
              {
              	   pdnp.A_IInWord |= IIN_NEED_TIME;    
                   pdnp.A_Cnt = 0;    
              }  
              pdnp.A_Cnt++;   
              DNP_Unsolicited_AllData();   
              DNP_aSend(); //发送应用数据  
              break;   
          
     }  
  
}  
  

/*************************************************************************************/
//  Function:
//    int DNP_Unsolicited_AllData(void)  
//
//  Description:
//    非请求响应所有数据(主动上报)CLASS0 (通常为静态数据)
//
//  Returns:
//    no error return 1;
//    error    return -1;
//  Remarks:
//    None
/*************************************************************************************/  
int DNP_Unsolicited_AllData(void)  
{  
  
    DNPBUF   *pdnp; 
    
    pdnp = My_DNP_bufptr;
      
    if(pdnp.ASDUFilled)
         return -1;    
  
    DNP_Respond_Class();   
      
    pdnp.ASDUFunc   = AP_UNSOLICITED_CODE;  
    pdnp.ASDULen    = pdnp.ASDUPos;  
    pdnp.ASDUPos    = 0;  
    pdnp.ASDUFilled = 1;  
    return 1;  
}  
  

/**************************************************************************************/
//  Function:
//	void DNP_Respond_Object(BYTE*, size_t, BYTE, BYTE, BYTE, BYTE, long, long)
//
//  Summary:
//	Response Master request/Command with data object(maybe include 1 more object) 
//	响应来自主站的请求/命令报文中的一个数据对象类型(可能包含多个数据对象类型)
//  Description:
//	none
//
//  Precondition:
//	None
//
//  Parameters:
//        *data,        缓存区指针                            
//        datalen,      缓存区长度                            
//        aFunc,        应用功能码                            
//        grp,          数据对象,=0无效                       
//        var,          对象变体 =0无效                       
//        ob_ind_size,  对象前缀索引字节数                    
//        start,        当ob_ind_size=0 即数据连续时 首点序号 
//        count         数据个数                              
//      
//  Return Values:
//        the size of object(s)
/**************************************************************************************/  
size_t DNP_Respond_Object(BYTE *data, size_t datalen, BYTE aFunc, BYTE grp, BYTE var, BYTE ob_ind_size, long start, long count)
{  
    size_t offset = 0;  
            
    DNPBUF   *pdnp; 
    
    pdnp = My_DNP_bufptr;  
  
    switch(aFunc)  
    {  
        case AP_READ_CODE:  
              switch(grp)  
              {  
                   case 0x3C: //Class 0 Data 
                        if(pdnp.ASDUFilled)  //ASDUBuf中尚有未发送的数据 
                            break;    
                        DNP_Respond_Class(var);  //Inside call DNP_Respond_Data(grp,var)
                        break; 
                         
                   case 0x01:  //single-bit binary input with(without) status
                   case 0x02:  //binary input change with/without time(relative time)
                   case 0x1E:  //Analog Input
                   case 0x20:  //Analog Change
                   case 0x52:  //Device Profile
                        if(pdnp.ASDUFilled)  //ASDUBuf中尚有未发送的数据
                            break;     
                        DNP_Respond_Data(grp,var);  
                        break; 
                        break;
                          
                   default:
                        pdnp.A_IInWord |=  IIN_OBJECT_UNKNOWN + IIN_PARAM_ERROR;  
                        return -1;    //不合法的数据请求(暂只处理CLASS DATA REQ)  
                        break;  
              }  
              break; 
        case AP_ASSIGN_CLASS_CODE:
             dnpCtr.en_class60 = TRUE;
             XEEWrite1BYTE(DNPV3_UNSOLOCIT_ADDR, 0x01);
             return -1;
             break;
              
        case AP_INIT_DATA_CODE:       //将数据初始化到缺省值
        case AP_INIT_APP_CODE:        //初始化应用程序
             ConfigFactoryDefault();   //This function is in CustomHTTPApp.c
             break;
             
        case AP_ENABLE_UNSOLICITED_CODE:  // 允许非请响应
             dnpCtr.en_unsol = TRUE;
             XEEWrite1BYTE(DNPV3_UNSOLOCIT_ADDR, 0x01); 
             return -1;
             break; 
             
        case AP_START_APP_CODE:   //启动应用程序
             return -1;
             break;
             
        //case AP_STOP_APP_CODE:  //停止应用程序
        //     break;
             
        case AP_DISABLE_UNSOLICITED_CODE: //停用非请报文
             break;
               
        case AP_DELAY_MEASUREMENT_CODE://响应链路延时(待...)  
             if(pdnp.ASDUFilled)  //ASDUBuf中尚有未发送的数据
                  break;    
             pdnp.ASDUPos += DNP_Respond_DelayTime(pdnp.ASDUBuf[pdnp.ASDUPos]);  
             pdnp.A_IInWord |= IIN_NEED_TIME;     
             break; 
              
        case AP_SELECT_CODE: //3 遥控选择 select one or more control points at an outstation.
                             //These may be control relay output, analog outputs or pattern control blocks. 
        case AP_OPERATE_CODE://4 遥控选择后执行 
                             //activate one or more control or analog outputs at an Outstation.
        case AP_DIRECT_OPERATE_CODE:  //5:直接操作  
                            //to activate one or more outputs or setpoints at an Outstation.
        case AP_DIRECT_OPERATE_NO_RESP_CODE://6 :直接操作，无确认  
             if(grp==0x0C)  //继电器控制(Control Relay Output block)  
             { 
             	short Ob;  
                if(ob_ind_size==1 && datalen>=12)  //1-octet index
                { 
                    Ob = data[offset++];
                    if (Ob>3)
                    {
                       pdnp.A_IInWord |= IIN_PARAM_ERROR;
                       return -1;  
                    }
                    DNP_YKOP(aFunc,Ob,&data[offset],11);  
                    offset = 12;    
                }   
                if(ob_ind_size==2 && datalen>=13 )  //2-Octet index
                {
                    Ob = data[offset] + data[offset+1]*256; 
                    if (Ob>3)
                    {
                       pdnp.A_IInWord |= IIN_PARAM_ERROR;
                       return -1;  
                    }
                    offset += 2;  
                    DNP_YKOP(aFunc,Ob,&data[offset],11);  
                    offset = 13;    
                }    
             }  
             return -1;  
             break;  
           
        case AP_WRITE_CODE:   
             switch(grp)  
             {  
               case 0x32:  //主站给子站对时  
                    pdnp.A_IInWord &= ~IIN_NEED_TIME;//0x0010;  
                    if(var==0x01)  //6 bytes  
                    //The time and date object is an information object that represents the absolute time of
                    //day and date. This object should be used for time-synchronization.
                    //Absolute Time is recorded as milliseconds since midnight, January 1st, 1970, at zero
                    //hours, zero minutes, zero seconds, and milliseconds.
                    {   
                            offset = ob_ind_size + 6;  
                            if(offset <= datalen && dnpCtr.en_syntime)  
                            { 
                            	data += ob_ind_size;  
                                DNP_SetTime(data, 6);    
                            }  
                    }  
                    else if(var==0x02)  //0x3202 TIME AND DATE WITH INTERVAL 
                    {  
                           //6 bytes ms  + 4 bytes Internal ms  
                            offset =o b_ind_size + 10;  
                            if(offset <= datalen && && dnpCtr.en_syntime)  
                            {  
                               data += ob_ind_size;  
                               DNP_SetTime(data, 10);          
                            }  
                    }  
                    else 
                    {
                        return -1;  
                    }
                    //DNP_Respond_APCI(gmRunPort);  
                    break;  
                case 0x50:  //Data Object 80主站清除子站设备内部状态位  
                    pdnp.A_IInWord &= ~IIN_DEVICE_RESTART;  
                    return -1;           //独立帧,不处理该帧其它数据    
                    break;  
               default:
                   pdnp.A_IInWord |=  IIN_OBJECT_UNKNOWN;
                   return -1;  
                   break;  
             }  
             break;  //case AP_WRITE_CODE:
         
         default: 
             pdnp.A_IInWord |=  IIN_FUNC_NOT_SUPPORTED; 
             return -1;  
             break;  
       } // end switch(aFunc)
  
       return offset;  
} 

/**************************************************************************************/
//  Function:
//	int DNP_YKOP(BYTE aFunc,short Ob, BYTE *data, int datalen)
//
//  Summary:
//	遥控响应  Control Relay output Block 
//	
//  Description:
//	The control relay output Block information object contains digital output control
//      parameters. These parameters define the type and duration of the digital output.
//      CtrlCode = data[0] & 0xf;    
//         0: null   
//         1: Pulse On - The point(s) is turned on for the specified on-time, turned off for the specified off-time and left in the off state.  
//         2: Pulse Off - The point(s) is turned off for the specified off-time, then turned on for the specified on-time and left in the on state.
//         3: Latch On - This latches the point(s) on.
//         4: Latch Off - This latches the point(s) off.
//         5-15: Undefined  
//  Precondition:
//	None
//
//  Parameters:
//        aFunc,        应用功能码                            
//        Ob,           Object index                       
//        *data,        缓存区指针(incoming data)                            
//        datalen,      缓存区长度                       
//  Return Values:
//        1
/**************************************************************************************/  
int DNP_YKOP(BYTE aFunc,short Ob, BYTE *data, int datalen)  
{   //41 01 e8 03 00 00 e8 03 00 00 01  (合闸 close)  
    //81 01                             (跳闸) 

    //BYTE         Act, Clear=0, CtrlCode, count;  
    //DWORD_VAL    msecs;  
   // BYTE         Status; 
    DNPBUF       *pdnp;  
        
    pdnp = My_DNP_bufptr;
    /****  
    CtrlCode = data[0] & 0xf;    
    //0: null   
    //1: Pulse On - The point(s) is turned on for the specified on-time, turned off for the specified off-time and left in the off state.  
    //2: Pulse Off - The point(s) is turned off for the specified off-time, then turned on for the specified on-time and left in the on state.
    //3: Latch On - This latches the point(s) on.
    //4: Latch Off - This latches the point(s) off.
    //5-15: Undefined
    
    Clear = (data[0] & 0x20)>>5; //BS1[5] (0: Normal; 1:clear)
      
    Act = (data[0] & 0xC0)>>6;  //BS2[6..7] (00 NUL; 01: close;  10 Trip)
      
    //PrintCode(data,11);  11 octets length
  
    if(Act==2)
    {
         Act = 0;  
    }
    else if(Act==0 || Act==3) 
    {
        return -1;                      
    }
                
    count = data[1];  
                  
    if(Act == 1)
    {     //The on-time field specifies the amount of time the digital output is to be turned on(ms) 
           msecs.v[0] = data[2];
           msecs.v[1] = data[3];
           msecs.v[2] = data[4];
           msecs.v[3] = data[5];
           
    }
    else   
    {      //msecs = data[6] + (data[7]<<8) + (data[8]<<16) + (data[9]<<24); 
           //The off-time field specifies the amount of time the digital output is to be turned off(ms) 
           msecs.v[0] = data[6];
           msecs.v[1] = data[7];
           msecs.v[2] = data[8];
           msecs.v[3] = data[9];
            
    }
                  
    Status = data[10];  
     
   //copy data to YK control structure
   YKCtr[op].enable   = TRUE; 
   YKCtr[op].ctrlcode = CtrlCode; 
   YKCtr[op].count    = count; 
   YKCtr[op].clear    = Clear;
   YKCtr[op].act      = Act;
   YKCtr[op].msecs    = msecs;
   YKCtr[op].status   = Status; 
    ****/ 
   if (!dnpCtr.localControl)
   { 
       pdnp.A_YKBuf[0] = Ob & 0xff;  
       pdnp.A_YKBuf[1] = (Ob>>8) & 0xff;
         
       memmove(&pdnp.A_YKBuf[2], data, datalen); 
          
       pdnp.A_YKLen = datalen + 2;
       //Add Output operation here!  
   }
     
   DNP_Back_YK(); 
                
   pdnp.A_YKLen = 0; 
    
   return 1;               
}



/**************************************************************************************/
//  Function:
//	int   dnp_Back_YK(void) 
//
//  Summary:
//	遥控命令直接应答(不等返校)
//	
//  Description:
//	The control relay output Block information object contains digital output control
//      parameters. These parameters define the type and duration of the digital output.
//  Precondition:
//	None
//
//  Parameters:
//      None                    
     
//  Return Values:
//        1
/**************************************************************************************/   
int DNP_Back_YK(void)   
{  
      DNPBUF    *pdnp; 
         
      BYTE      *data; 
       
      UINT      datalen = 0; 
      
      pdnp = My_DNP_bufptr;
      
      data = pdnp.ASDUBuf;
       
      datalen = pdnp.A_YKLen; 
       
      if(pdnp.ASDUFilled || datalen==0)
           return -1; 
              
      memmove(data, pdnp.A_YKBuf, MIN(40,datalen));   
  
      pdnp.ASDUFunc   = AP_RESPONSE_CODE;//AP_UNSOLICITED_CODE;  
      pdnp.ASDULen    = datalen;  
      pdnp.ASDUPos    = 0;  
      pdnp.ASDUFilled = 1;
        
      DNP_aSend(); 
       
      return datalen;   
}    


 
//*************************************************************************************/
//  Function:
//    void DNP_Respond_Data(BYTE grp,BYTE var)  
//
//  Description:
//     响应/获取类型数据  All data will put into ASDUBuf[] with ASDUPos as index.
//  Remarks:
//    None
//*************************************************************************************/ 
void DNP_Respond_Data(BYTE grp,BYTE var)  
{  
     DNPBUF  *pdnp; 
     
     pdnp = My_DNP_bufptr; 
      
     switch(grp)  
     {  
           case 0x01:  //Binary Input    
                if(var==0x01) //targ==0x0101 单位YX值        --static 
                {  
                    pdnp.ASDUPos += Getdigit0101(&pdnp.ASDUBuf[pdnp.ASDUPos]);  
                }
                else   //  targ==0x0102   //带有Status的二进制输入 --static   
                {
                    pdnp.ASDUPos += Getdigit0102(&pdnp.ASDUBuf[pdnp.ASDUPos]);  
                }
                break; 
                      
           case 0x02:  //Binary Input Change
                if(var==0x01) //  targ==0x0201      --event   no time 
                 { 
                     pdnp.ASDUPos += Getdigit0201(&pdnp.ASDUBuf[pdnp.ASDUPos]);  
                 }
                else // targ==0x0202    -- event with time   
                 {
                     pdnp.ASDUPos += Getdigit0202(&pdnp.ASDUBuf[pdnp.ASDUPos]);//带时标的变位YX  
                 }
                break;
                
           case 0x0A:  //遥控状态(DO)  Binary Output 
                if (var == 0x01)  //Binary Output  targ ==0x0A01
                {
                   pdnp.ASDUPos += GetDigit0A01(&pdnp.ASDUBuf[pdnp.ASDUPos]); 
                }
                else if (var == 0x02) //BINARY OUTPUT STATUS   targ ==0x0A02
                {
                   pdnp.ASDUPos += GetDigit0A02(&pdnp.ASDUBuf[pdnp.ASDUPos]);  
                }
                break;      
           /******                
           case 0x1E:  //30 Analog Input
                if(var==02) //targ ==0x1E02   16-bit Analog Input + FLAG  static 
                {  
                     pdnp.ASDUPos += Getana16Fdata(&pdnp.ASDUBuf[pdnp.ASDUPos]);  
                }
                else if (var == 04)   //targ ==0x1E04  16-bit       static 
                {  
                     pdnp.ASDUPos += Getana16data(&pdnp.ASDUBuf[pdnp.ASDUPos]);  
                }
                break; 
                  
           case 0x20:   //16-Bit Analog Change event without time
                 //targ ==0x2002   16 bit +FLAG  EVENT  
                pdnp.ASDUPos += Getana16data2002(&pdnp.ASDUBuf[pdnp.ASDUPos]);  
               break; 
               *****/
           case 0x52: ////Data Object 82 - Variation: 01 Device Profile
               pdnp.ASDUPos += GetProfile5201(&pdnp.ASDUBuf[pdnp.ASDUPos]);
               break;
     } //end switch  
}  



//*************************************************************************************/
//  Function:
//    BOOL DNP_Respond_Class(BYTE var)  
//
//  Description:
//     响应类别数据 
//  Remarks:
//    None
//*************************************************************************************/  
void DNP_Respond_Class(void)  
{  
    DNP_Respond_Data(0x01, 0x01); 
    DNP_Respond_Data(0x01, 0x02);
    DNP_Respond_Data(0x02, 0x01);
    DNP_Respond_Data(0x02, 0x02);
    DNP_Respond_Data(0x0a, 0x01);
    DNP_Respond_Data(0x0a, 0x02); 
}   

//*************************************************************************************/
//  Function:
//    int DNP_Respond_AppLayer(void)  
//
//  Description:
//    
//  Remarks:
//    None
//*************************************************************************************/ 
int DNP_Respond_AppLayer(void)  
{  
    unsigned char  grp;  
    unsigned char  var;  
    unsigned char  qc;  
    int            udlen = 0;            //1 AC + 1 FC    
    int            index = 0;  
    int            count = 0;  
    int            start = 0,stop;  
    unsigned char  ob_ind_size;     //对象前缀索引字节数  
    int            offset;
    
    DNPBUF         *pdnp; 
    DNP_ALAYER     *papp; 
     
    BYTE           aSeq,aCon,aFunc;  
    
    pdnp = My_DNP_bufptr;
    
    papp = pdnp.APDURecvBuf;
      
    if(pdnp.A_RecvBufST != AST_READY || pdnp.APDURecvLen<2)
    {
         return -1;//应用层接收缓存区无效  
    }
      
   
    aSeq = APSEQ(papp->AC);    
    aCon = APCON(papp->AC);  
    aFunc = papp->FC;  
      
    if(aSeq<16)   //master station requests and all Outstation responses(NOT Unsolicited Responses)
    {
         pdnp.A_RecvSeq1 = aSeq;
    }
    else  //unsolicited responses from Outstations
    {
    	 pdnp.A_RecvSeq2 = aSeq;
    }  
  
  
    if(aCon)  //indicates the sending application is expecting a confirmation from the receiving application  
    {         // of the reception of the fragment.  
         DNP_Confirm_APCI();  // 应用层控制字节（APCON=0X20：必须确认）   
    }
      
    if(aFunc == AP_CONFIRM_CODE && pdnp.A_SendBufST == AST_WAITACK)  
    {  
        pdnp.A_SendBufST = AST_DONE;//上一个应用层发送完毕  
    }  
  
    if(pdnp.ASDUFilled == FALSE)  //ASDUBuf中没有未发送的数据，所有的数据已经发送出去
    {  
        pdnp.ASDULen = pdnp.ASDUPos = 0;  
    } 
            
    udlen = pdnp.APDURecvLen - 2; 
     
    if(pdnp.DIR) //Master station 
    {        
       index = 2;  
    } 
      
    while(udlen >= index + 3)       //2OB +1QC  
    {  
            grp = papp->aData[index++];  
            var = papp->aData[index++];  
            qc  = papp->aData[index++];   
              
            if((qc & 0xf) >= 10)
            //This Qualifier Code values are reserved and should not be used(10 12 13 14 15) 
            //11 is used to specify objects when other Qualifier Codes are inadequate
            {  //若在请求帧中出现此类限定词码则认为此帧所有对象无效  
                return -1;    
            }  
            else  
            {  
                //处理指标规模(说明数据对象是否带前置索引)  
                 switch((qc & 0x70)>>4)       
                 {  
                        case 0:ob_ind_size=0; break;    //对象无前置索引  
                        case 1:ob_ind_size=1; break;   //1 octet identifier size
                        case 2:ob_ind_size=2; break;   //2 octet identifier size
                        case 3:ob_ind_size=4; break;   //4 octet identifier size
                        default:return -1;    //4 5 6 前置对象规模 暂不处理,对象大小由对象数据库定义确定  
                                            //不存在的指标规模，视为无效报文  
                 }   
                //处理限定词码(描述并处理变程字节)  
                switch(qc & 0xf)  
                {  
                        case 0:    //8 bit start、stop  in range  
                        case 3:    //将绝对地址与相对地址一样处理  
                             //if(udlen < index+2)
                             //     return -1 ;  
                             start = papp->aData[index++];  
                             stop  = papp->aData[index++];  
                             count = stop - start + 1;  
                             break;  
                        case 1:    //16 bit start、stop  in range  
                        case 4:  
                             if(udlen < index + 4)
                                 return -1;  
                             start = papp->aData[index+1]*256 + papp->aData[index];  
                             index += 2;  
                             stop = papp->aData[index+1]*256 + papp->aData[index];  
                             index += 2;  
                             count = stop - start + 1;  
                             break;  
                        case 2:    //32 bit start、stop  in range  
                        case 5:  
                             if(udlen < index + 8)
                                 return -1;  
                             start = papp->aData[index+3]*0x1000000 + papp->aData[index+2]*0x10000 
                                     + papp->aData[index+1]*0x100 + papp->aData[index]; 
                                      
                             index += 4; 
                              
                             stop = papp->aData[index+3]*0x1000000 + papp->aData[index+2]*0x10000 
                                    + papp->aData[index+1]*0x100 + papp->aData[index]; 
                                     
                             index += 4;  
                             count = stop - start + 1;  
                             break;  
              
                        case 6:  //range 段为0字节  
                             count = 1;    
                             break; 
                              
                        case 7:   //8 bit single field quantity
                             if(udlen < index + 1)
                                  return -1;  
                             count = papp->aData[index];  
                             index++;  
                             break;
                               
                        case 8:  //16 bit single field quantity
                             if(udlen < index + 2)
                                 return -1;  
                             count = papp->aData[index+1]*256 + papp->aData[index];  
                             index += 2;  
                             break;
                               
                        case 9:  //32 bit single field quantity
                             if(udlen < index + 4)
                                  return -1;  
                             count = papp->aData[index+3]*0x1000000 + papp->aData[index+2]*0x10000 
                                     + papp->aData[index+1]*0x100 + papp->aData[index];  
                             index+=4;  
                               
                             break;  
                        default:  
                             return -1;  
              } // end switch 
            } //end else  
            if(pdnp.DIR == 0) //This is a outstation  
            {        
                   offset = DNP_Respond_Object(&papp->aData[index], udlen - index,  papp->FC, grp, var,ob_ind_size, start,count);  
                   
                   if(offset<0)  
                       break;  
                   else 
                       index += offset;  
            }  
            else  
            {  
              //dnpmas_Data(gmRunPort,pALayer,udlen, index,grp,var,ob_ind_size,start,count);  
            }  
            
    } //end while
   
    if(aFunc == AP_DELAY_MEASUREMENT_CODE)//HARRIS  
    {  
         if(!pdnp.ASDUFilled)   
         {   
             pdnp.ASDUPos += DNP_Respond_DelayTime(&pdnp.ASDUBuf[pdnp.ASDUPos]);  
             pdnp.A_IInWord |= IIN_NEED_TIME;     
         }  
    }  
    if(pdnp.ASDUPos == 0)  
    {  
      if(aFunc != AP_CONFIRM_CODE)  
          DNP_Respond_APCI();      
    }  
    else  //ASDUBuf已经被填充，并发送出去. 
    {  
          pdnp.ASDUFunc   = AP_RESPONSE_CODE;  
          pdnp.ASDULen    = pdnp.ASDUPos;  
          pdnp.ASDUPos    = 0;  
          pdnp.ASDUFilled = 1;  
          DNP_aSend();  
    }  
    
    return 1;  
}  

/*************************************************************************************/
//  Function:
//    int DNP_Respond_DelayTime(BYTE *buf)  
//
//  Description:
//    
//  Remarks:
//    None
/*************************************************************************************/ 
int DNP_Respond_DelayTime(BYTE *buf)  
{  
     size_t datalen = 0;  
     
     //if(bufsize-6 <= 0)
     //     return 0;  
      
     buf[datalen++] = 0x34; //grp  
     buf[datalen++] = 0x02; //var   
     buf[datalen++] = 0x07; //qc Qualifier Codes 7, 8 and 9 are used to indicate that the Range Field consists of
                            //a single count indicating the number of data objects in question.   
     buf[datalen++] = 0x01;  //Range, [0..1], 2 byte data
     buf[datalen++] = 0x0a;//10;  //10毫秒  
     buf[datalen++] = 0x00;//0x00;  
           
     return datalen;  
}  

/*************************************************************************************/
//  Function:
//    size_t  Getdigit0101(BYTE *buf)  
//
//  Description:
//     Put 4 Input States.
//  Remarks:
//    None
/*************************************************************************************/ 
size_t  Getdigit0101(BYTE *buf)  
{  
     buf[0] = 0x01; //grp //  
     buf[1] = 0x01; //var  
     buf[2] = 0x07; //qc   1-octet count of objects
     buf[3] = 4;    //4 Objects, Only 1-BYTE  
       
     buf[4] =  CurrentInputState;
 
     return 5;  
} 

/*************************************************************************************/
//  Function:
//    size_t  Getdigit0102(BYTE *buf) 
//
//  Description:
//       The 4 Bytes are for 4 Inputs 
//
//      "The on-line bit" indicates that the binary input point has been read successfully.
//      If this field is set to off-line, the state of the digital point may not be correct.
//
//      "The restart bit" indicates that the field device that originated the data object is
//      currently restarting. This device may be the device reporting this data object.
//
//      "The communication lost bit" indicates that the device reporting this data object
//      has lost communication with the originator of the data object.
//
//      "The remote forced data bit" indicates that the state of the binary input has been
//      forced to its current state at a device other than the end device.
//
//      "The local forced data bit indicates" that the state of the binary input has been
//      forced to its current state at the end device.
//
//      "The chatter filter bit" indicates that the binary input point has been filtered in
//      order to remove unneeded transitions in the state of the point.
//
//      "The state bit" indicates the current state of the binary input point. 
//  Remarks:
//     Object Coding:
//                   7 | 6 | 5 | 4 | 3 | 2 | 1 | 0
//       BS8 [0..7]
//       On-line              = BS1 [0] <0, off-line; 1, on-line>
//       Restart              = BS1 [1] <0, normal; 1, restart>
//       Communication lost   = BS1 [2] <0, normal; 1, lost>
//       Remote forced data   = BS1 [3] <0, normal; 1, forced>
//       Local forced data    = BS1 [4] <0, normal; 1, forced>
//       Chatter filter       = BS1 [5] <0, normal; 1, filter on>
//       Reserved             = BS1 [6] <0>
//       State                = BS1 [7] <0, 1 BIN>
/*************************************************************************************/
size_t  Getdigit0102(BYTE *buf)  
{  
    BYTE state, i;
    BYTE datalen;
        
    buf[datalen++] = 0x01; //grp  
    buf[datalen++] = 0x02; //var   
    buf[datalen++] = 0x00; //qc  
    buf[datalen++] = 0; //start  
    buf[datalen++] = 3; //stop  
    
    for (i=0; i<MAX_INPUT_NUM; i++)
    {
       state = IsSet(CurrentInputState,i);  
       buf[datalen++] = state<<7 | 0x01; // 0x01 is the binary input status
    }
      
    return 9;  
} 

/*************************************************************************************/
//  Function:
//    size_t  Getdigit0102(BYTE *buf) 
//
//  Description:
//       Binary Input change without time
//      "The on-line bit" indicates that the binary input point has been read successfully.
//      If this field is set to off-line, the state of the digital point may not be correct.
//
//      "The restart bit" indicates that the field device that originated the data object is
//      currently restarting. This device may be the device reporting this data object.
//
//      "The communication lost bit" indicates that the device reporting this data object
//      has lost communication with the originator of the data object.
//
//      "The remote forced data bit" indicates that the state of the binary input has been
//      forced to its current state at a device other than the end device.
//
//      "The local forced data bit indicates" that the state of the binary input has been
//      forced to its current state at the end device.
//
//      "The chatter filter bit" indicates that the binary input point has been filtered in
//      order to remove unneeded transitions in the state of the point.
//
//      "The state bit" indicates the current state of the binary input point. 
//  Remarks:
//     Object Coding:
//                  | 7 | 6 | 5 | 4 | 3 | 2 | 1 | 0 |
//        BS8 [0..7]
//       On-line              = BS1 [0] <0, off-line; 1, on-line>
//       Restart              = BS1 [1] <0, normal; 1, restart>
//       Communication lost   = BS1 [2] <0, normal; 1, lost>
//       Remote forced data   = BS1 [3] <0, normal; 1, forced>
//       Local forced data    = BS1 [4] <0, normal; 1, forced>
//       Chatter filter       = BS1 [5] <0, normal; 1, filter on>
//       Reserved             = BS1 [6] <0>
//       State                = BS1 [7] <0, 1 BIN>
/*************************************************************************************/
size_t  Getdigit0201(BYTE *buf)  
{  
    BYTE state, i,quantity=0;
    BYTE datalen;
    
    buf[datalen++] = 0x02; //grp  
    buf[datalen++] = 0x01; //var   
    buf[datalen++] = 0x17; //qc   the Format is | Quantity | Index 1 + Data Object 1| ... |Index n+Data Object n|
    //buf[datalen++] = 0; //Quantity  
    datalen++; //skip the Quantity of object first
    for (i=0; i<MAX_INPUT_NUM, gdnp0202[i].isChange; i++)
    {
          quantity++;
          buf[datalen++] = i;   //objects are prefixed with a 1 octet index
          ////Data Object
          state = IsSet(CurrentInputState,i);  
          buf[datalen++] = state<<7 | 0x01; // 0x01 is the binary input status
    }
    buf[3] = quantity-1; //Quantity 
    
    return datalen - 1;    
     
}



/*************************************************************************************/
//  Function:
//    size_t  Getdigit0202(BYTE *buf) 
//
//  Description:
//       Binary Input change with time
//      "The on-line bit" indicates that the binary input point has been read successfully.
//      If this field is set to off-line, the state of the digital point may not be correct.
//
//      "The restart bit" indicates that the field device that originated the data object is
//      currently restarting. This device may be the device reporting this data object.
//
//      "The communication lost bit" indicates that the device reporting this data object
//      has lost communication with the originator of the data object.
//
//      "The remote forced data bit" indicates that the state of the binary input has been
//      forced to its current state at a device other than the end device.
//
//      "The local forced data bit indicates" that the state of the binary input has been
//      forced to its current state at the end device.
//
//      "The chatter filter bit" indicates that the binary input point has been filtered in
//      order to remove unneeded transitions in the state of the point.
//
//      "The state bit" indicates the current state of the binary input point.
//      "Time of occurrence" is recorded as milliseconds since midnight, January 1st, 1970, at
//           zero hours, zero minutes, seconds, and milliseconds. 
//  Remarks:
//     Object Coding:
//                              FLAG
//                  | 7 | 6 | 5 | 4 | 3 | 2 | 1 | 0 |
//                  |       TIME OF OCCURRENCE      |    
//                  | 7 | 6 | 5 | 4 | 3 | 2 | 1 | 0 |
//                  | 15| 14| 13| 12| 11| 10| 9 | 8 |
//                  | 23| 22| 21| 20| 19| 18| 17| 16|
//                  | 31| 30| 29| 28| 27| 26| 25| 24|
//                  | 39| 38| 37| 36| 35| 34| 33| 32|
//                  | 47| 46| 45| 44| 43| 42| 41| 40| 
//        SQ2 {FLAG       =   BS8 [0..7]
//            Time of Occurrence = UI48[0..47] < 2^48 -1 ms
//            }       
//       On-line              = BS1 [0] <0, off-line; 1, on-line>
//       Restart              = BS1 [1] <0, normal; 1, restart>
//       Communication lost   = BS1 [2] <0, normal; 1, lost>
//       Remote forced data   = BS1 [3] <0, normal; 1, forced>
//       Local forced data    = BS1 [4] <0, normal; 1, forced>
//       Chatter filter       = BS1 [5] <0, normal; 1, filter on>
//       Reserved             = BS1 [6] <0>
//       State                = BS1 [7] <0, 1 BIN>
/*************************************************************************************/
size_t  Getdigit0202(BYTE *buf)  
{  
    BYTE state, i,quantity=0;
    BYTE datalen;
    
    QWORD_VAL  utcms;
        
    buf[datalen++] = 0x02; //grp  
    buf[datalen++] = 0x02; //var   
    buf[datalen++] = 0x17; //qc   the Format is | Quantity | Index 1+ Data Object 1| ... |Index n+Data Object n|
    //buf[datalen++] = 0; //Quantity  
    datalen++; //skip the Quantity of object first
    for (i=0; i<MAX_INPUT_NUM, gdnp0202[i].isChange; i++)
    {
          quantity++;
          buf[datalen++] = i;   //objects are prefixed with a 1 octet index
          //Data Object
          state = IsSet(CurrentInputState,i);  
          buf[datalen++] = state<<7 | 0x01; // 0x01 is the binary input status

          utcms.Val = LocalTime2UTC(&gdnp0202[i].eventTime, &gdnp0202[i].eventDate); //This function is in SNTP.c
          for(j=0;j<6; j++)
          {
             buf[datalen++] = utcms.v[j];
          }
    }

    buf[3] = quantity-1; //Quantity 

    return datalen - 1;    
     
}


/*************************************************************************************/
//  Function:
//    size_t  GetDigit0A01(BYTE *buf) 
//
//  Description:
//      Binary Output
//  Remarks:
//       Object Coding:   | 0 |
//       BS1 [0..0]
//       State = BS1 [0] <0,1 BIN>
//       
//       Transmission of the data object is always pre-formed in complete octets, with
//       unoccupied bit positions set to zero. The following example illustrates the packing of
//       n of these data objects:
//          | 7 | 6 | 5 | 4 | 3 | 2 | 1 | 0 |
//          |15 | 14| 13| 12| 11| 10| 9 | 8 |
//               ..........
//          | 0 | 0 | 0 | 0 |n-1|n-2|n-3|n-4|
/*************************************************************************************/ 
size_t GetDigit0A01(BYTE *buf)  
{  
    
    buf[0] = 0x0A; //grp //  
    buf[1] = 0x02; //var  
    buf[2] = 0x07; //qc   //1-octet count of objects
    buf[3] = 4;    //4 Objects, in Only 1-BYTE.  
    buf[4] =  CurrentOutputState>>4;
 
    return 5;  
}  

/*************************************************************************************/
//  Function:
//    size_t GetDigit0A02(BYTE *buf)  
//
//  Description:
//       The 4 Bytes are for 4 Outputs 
//
//      "The on-line bit" indicates that the binary input point has been read successfully.
//      If this field is set to off-line, the state of the digital point may not be correct.
//
//      "The restart bit" indicates that the field device that originated the data object is
//      currently restarting. This device may be the device reporting this data object.
//
//      "The communication lost bit" indicates that the device reporting this data object
//      has lost communication with the originator of the data object.
//
//      "The remote forced data bit" indicates that the state of the binary input has been
//      forced to its current state at a device other than the end device.
//
//      "The local forced data bit indicates" that the state of the binary input has been
//      forced to its current state at the end device.
//
//      "The chatter filter bit" indicates that the binary input point has been filtered in
//      order to remove unneeded transitions in the state of the point.
//
//      "The state bit" indicates the current state of the binary input point. 
//  Remarks:
//     Object Coding:
//                   7 | 6 | 5 | 4 | 3 | 2 | 1 | 0
//       BS8 [0..7]
//       On-line              = BS1 [0] <0, off-line; 1, on-line>
//       Restart              = BS1 [1] <0, normal; 1, restart>
//       Communication lost   = BS1 [2] <0, normal; 1, lost>
//       Remote forced data   = BS1 [3] <0, normal; 1, forced>
//       Local forced data    = BS1 [4] <0, normal; 1, forced>
//       Chatter filter       = BS1 [5] <0, normal; 1, filter on>
//       Reserved             = BS1 [6] <0>
//       State                = BS1 [7] <0, 1 BIN>
/*************************************************************************************/
size_t GetDigit0A02(BYTE *buf)  
{  
    BYTE state, i;
    BYTE datalen;
        
    buf[datalen++] = 0x0A; //grp  
    buf[datalen++] = 0x02; //var   
    buf[datalen++] = 0x00; //qc  
    buf[datalen++] = 0; //start  
    buf[datalen++] = 3; //stop  
    
    for (i=0; i<MAX_OUTPUT_NUM; i++)
    {
       state = IsSet(CurrentOutputState,i+4);  
       buf[datalen++] = state<<7 | 0x01; // 0x01 is the binary input status
    }
      
    return 9;
} 


size_t GetProfile5201(BYTE *buf)  
{
     buf[0] = 0x52; //grp 
     buf[1] = 0x01; //var
     buf[2] = 0x06; //Objects packed without a prefix, no range field used, Implies all values
     
     buf[3] = 0x06; //The bit positions 0 .. 63 correspond to DNP Application Layer function codes 0 to 63.
     buf[4] = 0x04; //For request function codes beyond 63
     buf[5] = 0x00;
     buf[6] = 0x00;
     buf[7] = 0x00;
     buf[8] = 0x00;
     buf[9] = 0x00;
     buf[10] = 0x00;
     
     buf[11] = 0x03; //NumObjects
     buf[12] = 0x00;
     
     buf[13] = 0x01;
     buf[14] = 0x01;
     buf[15] = 0x07;
     buf[16] = 0x04;
     
     buf[17] = 0x01;
     buf[18] = 0x02;
     buf[19] = 0x00;
     buf[20] = 0x00;
     buf[21] = 0x03;  
     
     buf[22] = 0x02;
     buf[23] = 0x01;
     buf[24] = 0x17;
     buf[25] = 0x04; 
     
     buf[26] = 0x02;
     buf[27] = 0x02;
     buf[28] = 0x17;
     buf[29] = 0x04;    
     
     buf[30] = 0x0A;
     buf[31] = 0x01;
     buf[32] = 0x07;
     buf[33] = 0x04; 
     
     buf[34] = 0x0A;
     buf[35] = 0x02;
     buf[36] = 0x00;
     buf[37] = 0x00;
     buf[38] = 0x03;
     
     return 39;     	
}

/*************************************************************************************/
//  Function:
//    int DNP_SetTime(BYTE *data, int Len)    
//
//  Description:
//        响应主站对时    Synchronize time with Master station
//  Remarks:
//    None
/*************************************************************************************/   
int DNP_SetTime(BYTE *data, int Len)  
{   
    QWORD_VAL msecs;  //64-bit unsigned
    DWORD     secs;   //32-bit unsigned
    
    if(Len<6)
        return 0; 
         
    for (i=0; i<6; i++)
    {
        msecs.v[i] = data[i];
    }

    secs = (DWORD)(msecs.Val/1000);

    WriteUTC2RTC(secs); //This function is in SNTP.c
    
    return 1;  
}         


/*************************************************************************************/
//  Function:
//    WORD crc_ccitt(BYTE *q, int len)  
//
//  Description:
//        CRC查表法    
//  Remarks:
//    None
/*************************************************************************************/
WORD crc_ccitt(BYTE *q, int len)
{
    WORD crc = 0;

    while (len-- > 0)
    {
       crc = ccitt_table[(crc >> 8 ^ *q++) & 0xff] ^ (crc << 8);
    }
    return ~crc
}

//CRC计算法
#define POLY16     0x3D65  // 该位为简式书写 实际为0x13D65
#define CRC_SEED   0xFFFF 
/*************************************************************************************/
//  Function:
//    WORD crc16(BYTE *buf, WORD length)  
//
//  Description:
//      计算长度为Length的buf的CRC值      
//  Remarks:
//    None
/*************************************************************************************/
WORD crc16(BYTE *buf, WORD length)
{
  WORD shift,data,val;
  int i;
  
  shift = CRC_SEED;

  for(i=0; i<length; i++) 
  {
       if((i % 8) == 0)
       {
         data = (*buf++)<<8;
       }
       val = shift ^ data;
       shift = shift<<1;
       data = data <<1;
       if(val & 0x8000)
       {
         shift = shift ^ POLY16;
       }
  }
  return shift;
}

//WORD CalcCRC(const BYTE* aInput, size_t aLength, const WORD* apTable, unsigned int aStart, bool aInvert)
/*************************************************************************************/
//  Function:
//    size_t Getana16data2002(BYTE *buf,size_t bufsize)  
//
//  Description:
//        //变化YC Event    
//  Remarks:
//    None
/*************************************************************************************/
WORD CalcCRC(const BYTE* aInput, size_t aLength) //, const WORD* apTable)

{
	WORD CRC, index;

	//CRC = aStart;   
        CRC = 0x0;   //aStart always is 0000;
	for(size_t i = 0; i < aLength; i++) 
	{
	     index = (CRC ^ aInput[i]) & 0xFF;
	     CRC = mpCrcTable[index] ^ (CRC >> 8);
	}
	//if(aInvert) CRC = (~CRC) & 0xFFFF;
        CRC = (~CRC) & 0xFFFF;   //aInvert is always true
	return CRC;
}


//PrecomputeCRC(mpCrcTable, 0xA6BC);
//Precomputed CRC lookup table
//aPolynomial: 0xA6BC (from right to left)
/*************************************************************************************/
//  Function:
//    size_t Getana16data2002(BYTE *buf,size_t bufsize)  
//
//  Description:
//        //变化YC Event    
//  Remarks:
//    None
/*************************************************************************************/
void InitCrcTable(void)
{
	unsigned int i, j, CRC;

	for(i = 0; i < 256; i++) 
	{
		CRC = i;
		for (j = 0; j < 8; ++j) 
		{
		       if(CRC & 0x0001) 
		           CRC = (CRC >> 1) ^ 0xA6BC;
		       else CRC >>= 1;
		}
		mpCrcTable[i] = CRC;
	}
}


/*************************************************************************************/
//  Function:
//    size_t Getana16data2002(BYTE *buf,size_t bufsize)  
//
//  Description:
//        //变化YC Event    
//  Remarks:
//    None
/*************************************************************************************/
void AddCRC(const BYTE * aInput, size_t aLength)
{
	unsigned int crc = CalcCRC(aInput, aLength);

	aInput[aLength] = crc & 0xFF; //set the LSB
	aInput[aLength + 1] = (crc >> 8) & 0xFF; //set the MSB
}

/*************************************************************************************/
//  Function:
//    bool IsCorrectCRC(const BYTE *aInput, size_t aLength)  
//
//  Description:
//        To check the CRC in the buffer which has aLength whether it is correct, CRC is located at the last 2 Bytes
//  Remarks:
//    None
/*************************************************************************************/
bool IsCorrectCRC(const BYTE *aInput, size_t aLength)
{
     WORD crc;
     BYTE hcrc, lcrc;
     
     crc = CalcCRC(aInput, aLength);
     hcrc = crc & 0xff;    
     lcrc = (crc>>8) & 0xff;
     
     if (lcrc != *(aInput+aLength) || hcrc != *(aInput+aLength+1)) 
        return FLASE;
     
     return TRUE;	
}



/**************************************************************************************/
//  Function:
//	void DNPv3TCPClient(void)
//
//  Summary:
//	This function maintains the TCP connection.
// 
//  Description:
//	none
//
//  Precondition:
//	Stack is initialized()
//
//  Parameters:
//      none
/**************************************************************************************/  
void DNPv3TCPClient(void)
{

	static DWORD	Timer;

	static enum _DNPv3State
	{
		SM_HOME = 0,
		SM_SOCKET_OBTAINED,
	} DNPv3TCPState = SM_HOME;
	
	if (dnpCtr.host_ip.Val == 0x0000)
	{
	     if(DNPv3ClientSocket.Socket != INVALID_SOCKET)
	     {
	     	  TCPDisconnect(DNPv3ClientSocket.Socket);
	          DNPv3ClientSocket.Socket = INVALID_SOCKET;
                  DNPv3TCPState = SM_HOME;
	     }
	     return;	
	}
	
	if (DNPv3ClientSocket.Socket == INVALID_SOCKET)
	{
	    DNPv3TCPState = SM_HOME;
	}
     
	switch(DNPv3TCPState)
	{
		case SM_HOME:
			// Connect a socket to the remote TCP server
			DNPv3ClientSocket.Socket = TCPOpen((PTR_BASE)&dnpCtr.host_ip.Val, TCP_OPEN_RAM_HOST, dnpCtr.port, TCP_PURPOSE_GENERIC_TCP_CLIENT);
			
			if(DNPv3ClientSocket.Socket == INVALID_SOCKET)
				break;

			DNPv3TCPState++;
			Timer = TickGet();
			break;

		case SM_SOCKET_OBTAINED:
		       // Wait for the remote server to accept our connection request
		       if (DNPv3ClientSocket.IsBuildConnection  ||  (!MACIsLinked())) 
                       {
                                 TCPDisconnect(DNPv3ClientSocket.Socket);
	        		 DNPv3ClientSocket.Socket = INVALID_SOCKET;
                                 DNPv3TCPState = SM_HOME;
                                 DNPv3ClientSocket.IsBuildConnection = FALSE;
                                 break;		
                        } 
			if(!TCPIsConnected(DNPv3ClientSocket.Socket))
			{
				// Time out if too much time is spent in this state
				if(TickGet()-Timer > 5*TICK_SECOND)
				{
					TCPDisconnect(DNPv3ClientSocket.Socket);
					DNPv3ClientSocket.Socket = INVALID_SOCKET;
					DNPv3TCPState--;
				}
				break;
			}

			Timer = TickGet();
			break;
			
		default:
			DNPv3TCPState = SM_HOME;
			break;
	}
}


/***************************
void DNPv3TCPClient_TLS(void)
{

	static DWORD	Timer;

	static enum _DNPv3State
	{
		TLS_SM_HOME = 0,
		TLS_SM_SOCKET_OBTAINED,
		TLS_SM_DONE
	} TLS_DNPv3TCPState = TLS_SM_DONE;
	
	if (dnpCtr.host_ip.Val == 0x0000)
	{
	     if(DNPv3ClientSocket.Socket != INVALID_SOCKET)
	     {
	     	 wolfSSL_free(DNPv3ssl);
                 wolfSSL_CTX_free(DNPv3ctx);
                 wolfSSL_Cleanup();		
	         TCPClose(DNPv3ClientSocket.Socket);
	         DNPv3ClientSocket.Socket = INVALID_SOCKET;
	     }
	     return;	
	}
	
	if (DNPv3ClientSocket.Socket == INVALID_SOCKET)
	{
	    DNPv3TCPState = SM_HOME;
	}
     
	switch(TLS_DNPv3TCPState)
	{
		case TLS_SM_HOME:
			// Connect a socket to the remote TCP server
			DNPv3ClientSocket.Socket = TCPOpen((PTR_BASE)&dnpCtr.host_ip.Val, TCP_OPEN_RAM_HOST, dnpCtr.port, TCP_PURPOSE_GENERIC_TCP_CLIENT);
			
			if(DNPv3ClientSocket.Socket == INVALID_SOCKET)
				break;
				
			wolfSSL_Init();      // initialize wolfSSL
			
                        if ((DNPv3ctx = wolfSSL_CTX_new(wolfTLSv1_client_method())) == NULL)
                        {
                             break;   //return FALSE;
                        }
                        
                        wolfSSL_CTX_set_verify(DNPv3ctx, SSL_VERIFY_NONE, 0);
                        wolfSSL_SetIOSend(DNPv3ctx, SocketSend);         //typedef int (*CallbackIOSend)(WOLFSSL *ssl, char *buf, int sz, void *ctx);
			wolfSSL_SetIORecv(DNPv3ctx, SocketReceive);     //typedef int (*CallbackIORecv)(WOLFSSL *ssl, char *buf, int sz, void *ctx);
    
                        if ((DNPv3ssl = wolfSSL_new(DNPv3ctx)) == NULL) 
                        {
                             break;
                        }
                        wolfSSL_set_fd(DNPv3ssl, DNPv3ClientSocket.Socket);	

			TLS_DNPv3TCPState++;
			Timer = TickGet();
			break;

		case TLS_SM_SOCKET_OBTAINED:
		       if (DNPv3ClientSocket.IsBuildConnection  ||  (!MACIsLinked())) 
                       {
                                 TCPDisconnect(DNPv3ClientSocket.Socket);
	        		 DNPv3ClientSocket.Socket = INVALID_SOCKET;
                                 TLS_DNPv3TCPState = TLS_SM_HOME;
                                 DNPv3ClientSocket.IsBuildConnection = FALSE;
                                 break;		
                        } 
                        
			if (wolfSSL_connect(DNPv3ssl) != SSL_SUCCESS)
			{
				// Time out if too much time is spent in this state
				if(TickGet()-Timer > 5*TICK_SECOND)
				{
					TCPDisconnect(DNPv3ClientSocket.Socket);
					DNPv3ClientSocket.Socket = INVALID_SOCKET;
					TLS_DNPv3TCPState--;
				}
				break;
			}

			Timer = TickGet();
			break;
			
		case TLS_SM_DONE:
			TLS_DNPv3TCPState = TLS_SM_HOME;
			break;
	}
}
************************/

/**************************************************************************************/
//  Function:
//	void Write_DNPv3_ETH(BYTE *buf, size_t len)
//
//  Summary:
//	Write DNPv3 Buffer data to Ethernet, and send it out.
// 
//  Description:
//	none
//
//  Precondition:
//	Stack is initialized()
//
//  Parameters:
//      buf, len
/**************************************************************************************/ 
void Write_DNPv3_ETH(BYTE *buf, size_t len)
{
     if(!TCPIsConnected(DNPv3ClientSocket.Socket))
     {
     	return;
     }
     if(TCPIsPutReady(DNPv3ClientSocket.Socket) < len)
	return;
	
     TCPPutArray(DNPv3ClientSocket.Socket, buf, len);
}


/*************************************************************************************/
//  Function:
//    void DNP_Get_Frame(void)     
//
//  Description:
//      Getting DNP frame from Ethernet/serial port, the pointer gmRunPort points to the 
//      gloable variable(structure RUN_PORT)
//
//  Parameters:
//      None
//
//  Remarks:
//      The length returned is the application layer data plus the CRC
/*************************************************************************************/
void DNP_RTU_Get_Frame(void)  
{  
     //int  k=0; 
     
     BYTE code;
      
     if(!TCPIsConnected(DNPv3ClientSocket.Socket))
     {
     	return;
     }
     
      while (TCPGet(DNPv3ClientSocket.Socket, &code))       //while(iget>0)  
      {  
           gmRunPort.bufdata[gmRunPort.bufpos++] = code;    
           
           if(gmRunPort.bufpos==1)          
           { 
           	if(gmRunPort.bufdata[0] != DNP_SYSNC1) //0x05
           	     gmRunPort.bufpos=0;  
           } 
           else if (gmRunPort.bufpos==2)  
           {  
           	if(gmRunPort.bufdata[1] != DNP_SYSNC2) //0x64
           	    gmRunPort.bufpos=0;  
           } 
           else if(gmRunPort.bufpos == 10)      
           {     
                 gmRunPort.buflen = DNP_AppDataLen(gmRunPort.bufdata[2] - DNP_MINIMUM_LEN) + 10 ; 
                 
                 if(10 >= gmRunPort.buflen)  //This means no application data
                 {  
                      pdnp.A_IInWord = 0;
                      DNP_RTU_PROCESS_DLINKPacket((DNP_LPDU)(gmRunPort.bufdata),10); 
                      gmRunPort.bufpos = 0;  //be ready to get next frame.                     
                 }  
           }  
           else if(gmRunPort.bufpos>10 && (gmRunPort.bufpos >= gmRunPort.buflen)) //There is application data
           {       
           	 pdnp.A_IInWord = 0;
           	 DNP_RTU_PROCESS_DLINKPacket((DNP_LPDU)(gmRunPort.bufdata),gmRunPort.bufpos);  
                 gmRunPort.bufpos = 0;     //be ready to get next frame.
           }  
     } //end while() 
}



/*************************************************************************************/
//  Function:
//    void DNP_Main(void)     
//
//  Description:
//    DNPv3/TCP entry
//
//  Parameters:
//      None
//
/*************************************************************************************/
void DNP_Main(void)
{
     if (!dnpCtr.enable)
     {
             if (dnpCtr.en_secure)
             {
                 wolfSSL_free(DNPv3ssl);
                 wolfSSL_CTX_free(DNPv3ctx);
                 wolfSSL_Cleanup();		
	         TCPClose(DNPv3ClientSocket.Socket);
	         DNPv3ClientSocket.Socket = INVALID_SOCKET;
	         DNPv3FreeDynAllocMem();
             }
             else
	     {
	     	  TCPDisconnect(DNPv3ClientSocket.Socket);
	          DNPv3ClientSocket.Socket = INVALID_SOCKET;
                  DNPv3FreeDynAllocMem();
	     }
             return;	
     }
     else 
     {
     	     if (ClientSocket.ValidConnection && ServerSocket.ValidConnection)
     	           dnpCtr.localControl = TRUE;
     	           
     	     DNPv3TCPClient();
     	     
     	     DNP_RTU_Get_Frame();
     	     
     	     DNP_RTU_Send_Frame();
     	     
     	     if (dnpCtr.en_class60)
     	     {
     	        DNP_Unsolicited_AllData();	
     	     }
    }
}

