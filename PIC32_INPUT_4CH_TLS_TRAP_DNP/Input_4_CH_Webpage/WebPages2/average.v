module Average(
      output reg  ready,
      output reg[15:0] odata,
      input [15:0] idata,
	    input clk);
           
reg[17:0] data_tmp;
reg[2:0] cnt;
 
initial
begin
   cnt = 0;
   headdone = 0;
   ready = 0;
   data = 64'h0;
   datatmp = 64'h0;
end


always @(posedge clk) 
begin
    if (!headdone)
    begin
       if (q == 32'h7cd215d8) 
	     begin   
	         cnt = 31;  
	         headdone = 1'b1; 
	         ready = 0;
	     end
    end
    else 
        begin
             if (cnt >= 34 && cnt< 98)
                begin
                  data[63:0] <= {data[62:0],rx};
                end
             else if (cnt >= 98 && cnt <114)
                begin
                  crc[15:0] = {crc[14:0], rx};
                  crc_tmp = 16'b0;
                end
             else if (cnt == 114)
                begin
                  for(k=0; k<8; k=k+1)
                     begin
                       if (k==0)
                               data_in = data[7:0];
                       else if (k==1)
                               data_in = data[15:8]; 
                       else if (k==2)
                               data_in = data[23:16];
					             else if (k==3)
                               data_in = data[31:24];
					             else if (k==4)
                               data_in = data[39:32];
					             else if (k==5)
                               data_in = data[47:40];
					             else if (k==6)
                               data_in = data[55:48];
					             else if (k==7)
                               data_in = data[63:56];
                     
                        for(i=7; i>=0; i=i-1)
                          begin
                            feedback     = crc_tmp[15] ^ data_in[i];
                            crc_tmp[15]  = crc_tmp[14];
                            crc_tmp[14]  = crc_tmp[13];
                            crc_tmp[13]  = crc_tmp[12];
                            crc_tmp[12]  = crc_tmp[11] ^ feedback;
                            crc_tmp[11]  = crc_tmp[10];
                            crc_tmp[10]  = crc_tmp[9];
                            crc_tmp[9]   = crc_tmp[8];
                            crc_tmp[8]   = crc_tmp[7];
                            crc_tmp[7]   = crc_tmp[6];
                            crc_tmp[6]   = crc_tmp[5];
                            crc_tmp[5]   = crc_tmp[4] ^ feedback;
                            crc_tmp[4]   = crc_tmp[3];
                            crc_tmp[3]   = crc_tmp[2];
                            crc_tmp[2]   = crc_tmp[1];
                            crc_tmp[1]   = crc_tmp[0];
                            crc_tmp[0]   = feedback;
                         end
                     end
                end
            else if (cnt == 115)
                begin
                    if (crc_tmp == crc)
                    begin
                         ready <= 1'b1; 
                         odata <= data; 
                         datatmp <= data;
                    end
                    else 
                    begin
                         ready <= 1'b0; 
                         odata <= datatmp; 
                    end
                end
			      else if (cnt == 116)
				        ready <= 1'b0;
            else  if (cnt>116) 
		            headdone <= 0;
        end
        cnt = cnt +  7'd1;
end    

endmodule                     
