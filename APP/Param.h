#ifndef _Param_H_
#define _Param_H_		 

#include "main.h"
#include "mymath.h"

#define DATA_LENGTH 			256
#define MIC_NUM 				16

typedef enum
{
	ERRTCP_RETICLE=0x01,//网线未连接
	ERRTCP_SERVER=0x02,	//服务器未连接
	ERRTCP_SOCK=0x04,		//以太网停止运行
}ENUMTcpStada;

typedef struct
{
	uint8_t sigHead[6];		//包头
	uint8_t checksum;		//校验和
	uint8_t len[4];        	//包头，包体长度
	uint8_t sigTail[6];		//包尾
}NetPacket;

typedef struct
{
	NetPacket netPacket;
	uint8_t M_Buf[2 * DATA_LENGTH * MIC_NUM];
	
	//int16_t TempBuf[DATA_LENGTH * MIC_NUM];
}SignalData;

/*lwip控制结构体*/
typedef struct  
{
	uint8_t   TCPEnable;							/* TCP通讯使能*/      
	char TCPSendFunStada;       /* TCP发送函数返回状态	0-OK	1-Err*/  
	char TCPStada;							/* TCP状态 big0-网线未连接	big1-服务器断开	big2-IP地址冲突（以太网停止运行）*/  
	
	uint8_t  ServerIP[4];            /* 远端主机IP地址 */ 
	uint32_t ServerPort;             /* 远端主机端口 */ 
	
    uint8_t mac[6];                  /* MAC地址 */
    uint8_t Device_ip[4];            /* 本机IP地址 */
    uint8_t Device_netmask[4];       /* 子网掩码 */
    uint8_t Device_gw[4];            /* 默认网关的IP地址 */
}lwip_dev;

/*	设置相关	*/
typedef struct
{
	lwip_dev LWIP;
}SetParam;

extern uint8_t beep_times;
extern SetParam strParam;
extern SignalData stSignalData;
void Param_Init(void);

#endif


