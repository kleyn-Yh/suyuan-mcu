#include "Param.h"			

uint8_t beep_times = 0;

SetParam strParam;

SignalData stSignalData;	//待发送的数据：包头+信号

/**
  * @brief  参数初始化
  *        
  * @param  mode-0参数初始化 mode-1回复出厂设置
  *  
  * @retval None
  */
void Param_Init(void)
{
	/*信号帧配置*/
	stSignalData.netPacket.sigHead[0] = 0xff;
	stSignalData.netPacket.sigHead[1] = 0xfd;
	stSignalData.netPacket.sigHead[2] = 0xfe;
	stSignalData.netPacket.sigHead[3] = 0xff;
	stSignalData.netPacket.sigHead[4] = 0x7b;
	stSignalData.netPacket.sigHead[5] = 0x7b;
	stSignalData.netPacket.checksum = 0x00;
	intToBytes(stSignalData.netPacket.len,5120*16);
	
	/*LWIP_服务器配置*/
	strParam.LWIP.ServerIP[0] = 12;
	strParam.LWIP.ServerIP[1] = 12;
	strParam.LWIP.ServerIP[2] = 12;
	strParam.LWIP.ServerIP[3] = 88;
	strParam.LWIP.ServerPort=1234;

	/*LWIP_设备配置*/
	strParam.LWIP.Device_ip[0] = 12;
	strParam.LWIP.Device_ip[1] = 12;
	strParam.LWIP.Device_ip[2] = 12;
	strParam.LWIP.Device_ip[3] = 77;
	strParam.LWIP.Device_netmask[0] = 255;
	strParam.LWIP.Device_netmask[1] = 255;
	strParam.LWIP.Device_netmask[2] = 255;
	strParam.LWIP.Device_netmask[3] = 0;
	strParam.LWIP.Device_gw[0] = 12;
	strParam.LWIP.Device_gw[1] = 12;
	strParam.LWIP.Device_gw[2] = 12;
	strParam.LWIP.Device_gw[3] = 1;
	
	
	/*传输方式 默认开启4G，关闭以太网*/
	strParam.LWIP.TCPEnable=1;

	
	strParam.LWIP.TCPStada=0;
	strParam.LWIP.TCPSendFunStada=0;
}

