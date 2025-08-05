#ifndef __MYMATH_H	 
#define __MYMATH_H	 
#include "stdlib.h"
#include "stm32f4xx_hal.h"
#include "Param.h"	
#include <math.h>
#include "arm_math.h"

#define F_COUNT 	500
#define M 			20

typedef struct
{
    unsigned int mantissa:23;
    unsigned int move:8;
     unsigned int sign:1;
}Node;

union CHAR_FLOAT_UN {
    char  chData[4];
    float floatData;
};
void intToBytes(uint8_t* at, int i);

int FloatToInt(Node *p);
float hex2Float(unsigned char* at);
void Float2str(char* at,float tmp);
char* HexToStr(unsigned short *pbSrc, int nLen);
char* HexToStr1(unsigned short *pbSrc, int nLen);
void modbus_crc16(uint8_t *data,uint16_t n,uint16_t *pcrc);
int8_t checkMBCRC16( uint8_t *pucFrame, uint16_t usLen );
uint16_t usMBCRC16( uint8_t *pucFrame, uint16_t usLen );
uint16_t CRC16_Check(const uint8_t *data,uint16_t len);
	
float * LMS_Filter(int itr, const float *xn, const float *dn, double mu, int length);
double eejcb(double an[][F_COUNT],int n,double eps,int jt);
//void init_delay_filter(void);
//void FIR_filter(int16_t* pInBuf, int16_t* pOutBuf, uint32_t blockSize, const float *pCoeffs, uint32_t numTaps);
//void delay_filter(int16_t *pIn, int16_t *pOut, uint32_t blockSize);
//extern float h[DELAY_TIME]; 
void FIR(int Length ,int  BLOCK_SIZE ,int BL ,float *input,float *output,float *B);
#endif
