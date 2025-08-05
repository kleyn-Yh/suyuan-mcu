#include "tcpclient.h"

#include "mymath.h"

extern struct netif gnetif;

/*TCP函数*/
int Lwip_Tsock = -1;//非常奇怪 sock变量必须共用，且不能通过函数传参

/**
  * @brief  LWIP初始化,设置本地IP和服务器IP
  *        
  * @param  None
  *  
  * @retval None
  */
void Lwip_UserInit(void)
{
	if(netif_is_link_up(&gnetif))
	{
		CLEAR_BIT(strParam.LWIP.TCPStada,ERRTCP_RETICLE);//清除网线断开连接
	}
	else
	{
		SET_BIT(strParam.LWIP.TCPStada,ERRTCP_RETICLE);//标记网线断开连接
	}
	
	/*设置本地IP*/
	Lwip_Set_Device_IP();
	/*连接TCP服务器*/
	Lwip_TCPConnect();
}

/**
  * @brief  手动修改Lwip设备的IP地址
  *        
  * @param  None
  *  
  * @retval None
  */
void Lwip_Set_Device_IP(void)
{
	ip4_addr_t ipaddr;
	ip4_addr_t netmask;
	ip4_addr_t gw;
	
	IP4_ADDR(&ipaddr, strParam.LWIP.Device_ip[0], strParam.LWIP.Device_ip[1], strParam.LWIP.Device_ip[2], strParam.LWIP.Device_ip[3]);
	IP4_ADDR(&netmask, strParam.LWIP.Device_netmask[0], strParam.LWIP.Device_netmask[1] , strParam.LWIP.Device_netmask[2], strParam.LWIP.Device_netmask[3]);
	IP4_ADDR(&gw, strParam.LWIP.Device_gw[0], strParam.LWIP.Device_gw[1], strParam.LWIP.Device_gw[2], strParam.LWIP.Device_gw[3]);
	
	netif_set_addr(&gnetif,&ipaddr,&netmask,&gw);
	
	/*网口重启*/
	netif_set_down(&gnetif);
	netif_set_up(&gnetif);
}

/**
  * @brief  连接TCP服务器
  *        
  * @param  None
  *  
  * @retval None
  */
struct sockaddr_in client_addr;
void Lwip_TCPConnect(void)
{
	uint16_t Port;
	char IPADDR[20];
	uint8_t ErrorFlag=0;
	
	closesocket(Lwip_Tsock);//断开连接
	
	Lwip_Tsock = socket(AF_INET, SOCK_STREAM, 0);
	if (Lwip_Tsock < 0)
	{
		ErrorFlag=1;
		goto ERROR;
	}
	
	if(strParam.LWIP.TCPEnable==1)
	{
		//①连接TCP服务器
		sprintf(IPADDR,"%d.%d.%d.%d",  strParam.LWIP.ServerIP[0],  strParam.LWIP.ServerIP[1],  strParam.LWIP.ServerIP[2],  strParam.LWIP.ServerIP[3]);
		Port = strParam.LWIP.ServerPort;
	}
	client_addr.sin_family = AF_INET;
	client_addr.sin_port = htons(Port);
	client_addr.sin_addr.s_addr = inet_addr(IPADDR);
	memset(&(client_addr.sin_zero), 0, sizeof(client_addr.sin_zero));
	if (connect(Lwip_Tsock,(struct sockaddr *)&client_addr,sizeof(struct sockaddr)) == -1)
	{
		ErrorFlag=2;
		closesocket(Lwip_Tsock);
	}
	ERROR:	
	switch (ErrorFlag)
  {
  	case 0:
			CLEAR_BIT(strParam.LWIP.TCPStada,ERRTCP_SERVER);//标记连接服务器成功
			CLEAR_BIT(strParam.LWIP.TCPStada,ERRTCP_SOCK);//标记连接服务器成功
			printf("\n以太网TCP连接成功");
  		break;
  	case 1:
			SET_BIT(strParam.LWIP.TCPStada,ERRTCP_SOCK);//标记连接服务器连接失败
			printf("\n以太网TCP连接失败,socket失败");
  		break;
  	case 2:
			SET_BIT(strParam.LWIP.TCPStada,ERRTCP_SERVER);//标记连接服务器连接失败
			printf("\n以太网TCP连接失败,connect失败");
  		break;
  	default:
  		break;
  }

}

/**
  * @brief  发送TCP运行状态
  *        
  * @param  TCP_STADA-TCP运行状态
  *  
  * @retval None
  */
void Screen_SendTCPStada(uint8_t TCP_STADA)
{
	char SendBuffer[20];
	
	
	if( TCP_STADA == 0 )
		sprintf(SendBuffer,"运行正常");
	if(strParam.LWIP.TCPSendFunStada!=0)
		sprintf(SendBuffer,"数据发送失败");
	if( READ_BIT(TCP_STADA,ERRTCP_SOCK) )
		sprintf(SendBuffer,"SOCK创建失败");
	if( READ_BIT(TCP_STADA,ERRTCP_SERVER) )
		sprintf(SendBuffer,"未连接服务器");
	if( READ_BIT(TCP_STADA,ERRTCP_RETICLE) )//优先级最高
		sprintf(SendBuffer,"网线未连接");
	
	
	printf("p[19].以太网状态.txt=\"%s\"\xff\xff\xff",SendBuffer);    
}

/**
 * @brief  TCP异常状态恢复
 *        
 * @param  None
 *  
 * @retval None
 */
void Lwip_TCPExceptionHandling(void)
{
	Screen_SendTCPStada(strParam.LWIP.TCPStada);//发送以太网状态
	if( READ_BIT(strParam.LWIP.TCPStada,ERRTCP_RETICLE) )
		return;
	if(strParam.LWIP.TCPSendFunStada!=0 || strParam.LWIP.TCPStada!=0)
	{
		strParam.LWIP.TCPSendFunStada=0;
		strParam.LWIP.TCPStada=0;
		Lwip_TCPConnect();
	}
}

/**
 * @brief  以太网向服务器发送数据
 *        
 * @param  
 *  
 * @retval 
 */
err_t Lwip_TCP_Send(char *SendBuffer)
{
	if (write(Lwip_Tsock,(char*)&SendBuffer,strlen(SendBuffer)) < 0)
		return 1;
	else
		return 0;
}

/**
 * @brief  以太网向服务器发送打包好的数据
 *        
 * @param  
 *  
 * @retval 
 */
uint8_t SendData_ToImx6ull(int Gsokt)
{
	static uint16_t send_times = 0;
	uint8_t ERRORFlag=0;
	uint32_t remainingByte = 16 * 2 * DATA_LENGTH;		//剩余字节数
	uint16_t sendByte = 0;					//发送的字节数
	uint8_t SendBuf[1024];
	uint8_t HeadBuf[11];
	
	uint8_t *dataBuf = stSignalData.M_Buf;
	
	HeadBuf[0] = stSignalData.netPacket.sigHead[0];
	HeadBuf[1] = stSignalData.netPacket.sigHead[1];
	HeadBuf[2] = stSignalData.netPacket.sigHead[2];
	HeadBuf[3] = stSignalData.netPacket.sigHead[3];
	HeadBuf[4] = stSignalData.netPacket.sigHead[4];
	HeadBuf[5] = stSignalData.netPacket.sigHead[5];
	HeadBuf[6] = stSignalData.netPacket.checksum;
	HeadBuf[7] = stSignalData.netPacket.len[0];
	HeadBuf[8] = stSignalData.netPacket.len[1];
	HeadBuf[9] = stSignalData.netPacket.len[2];
	HeadBuf[10] = stSignalData.netPacket.len[3];
	/* 10次后发送包头 */
	if(send_times == 0)
	{
		if (write(Gsokt,HeadBuf,sizeof(HeadBuf)) < 0)
		{
			ERRORFlag=1;
			goto ERROR;
		}
	}
	while(1)
	{
		if(remainingByte > 1024)
		{
			memcpy(SendBuf, dataBuf + sendByte,1024);
			if (write(Gsokt,(char*)&SendBuf,1024) < 0)
			{
				ERRORFlag=1;
				goto ERROR;
			}
			sendByte = sendByte + 1024;
			remainingByte = remainingByte - 1024;
		}
		else
		{
			memcpy(SendBuf, dataBuf + sendByte, remainingByte);
			if (write(Gsokt,(char*)&SendBuf,remainingByte) < 0)
			{
				ERRORFlag=1;
				goto ERROR;
			}
			remainingByte = 0;
		}
		if(remainingByte == 0)
		{
			sendByte = 0;
			break;
		}
	}
	send_times++;
	if(send_times >= 10)		//5条数据为1帧--0.1s
	{
		send_times = 0;
	}
	
	ERROR:
	if(ERRORFlag==1)
	{
		printf("\n★★★以太网 文件发送失败★★★\n");
	}
	return ERRORFlag;
}
