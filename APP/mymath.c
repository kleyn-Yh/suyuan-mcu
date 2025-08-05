#include "mymath.h"


// 将int数据转化为QByteArray类型
void intToBytes(uint8_t *at, int i)
{
    at[0] = (uint8_t)(0x000000ff & i);
    at[1] = (uint8_t)((0x0000ff00 & i) >> 8);
    at[2] = (uint8_t)((0x00ff0000 & i) >> 16);
    at[3] = (uint8_t)((0xff000000 & i) >> 24);
}

//------------------------------------------------------------------------
//函 数 名 |  hex2Float
//------------------------------------------------------------------------
//函数功能 | hex转Float
//------------------------------------------------------------------------
//输  入   |  void             | 输 出 |  无
//------------------------------------------------------------------------
float hex2Float(unsigned char *at)
{
    union CHAR_FLOAT_UN charFloat;
    charFloat.chData[0] = at[0];
    charFloat.chData[1] = at[1];
    charFloat.chData[2] = at[2];
    charFloat.chData[3] = at[3];
    float fl = charFloat.floatData;
    return fl;
}
//------------------------------------------------------------------------
//函 数 名 |  Float2str
//------------------------------------------------------------------------
//函数功能 | Float转hex
//------------------------------------------------------------------------
//输  入   |  void             | 输 出 |  无
//------------------------------------------------------------------------
void Float2str(char *at, float tmp)
{
    union CHAR_FLOAT_UN charFloat;

    charFloat.floatData = tmp;
    at[0] = charFloat.chData[3];//高字节在前
    at[1] = charFloat.chData[2];
    at[2] = charFloat.chData[1];
    at[3] = charFloat.chData[0];
}
//------------------------------------------------------------------------
//函 数 名 |  FloatToInt
//------------------------------------------------------------------------
//函数功能 | float转int
//------------------------------------------------------------------------
//输  入   |  void             | 输 出 |  无
//------------------------------------------------------------------------
int FloatToInt(Node *p)
{
    int a = p->mantissa ;
    int b = p->move - 127;
    int ar[23] = {0}; //开辟一个数组，用于存储23位尾码
    for (int i = 22; i >= 0; --i)
    {
        ar[i] = a % 2;
        a = a / 2;
    }
    int x = 1;
    for (int i = 0; i < b; i++) //转化成整形时，只需要读取整数部分，不能忽略系统省去的1。
    {
        x = x * 2 + ar[i];
    }
    if (p->sign == 0)return x; //判断符号
    if (p->sign != 0) return -x;
    else return 0;
}

//------------------------------------------------------------------------
//函 数 名 |  HexToStr
//------------------------------------------------------------------------
//函数功能 | 字符转换
//------------------------------------------------------------------------
//输  入   |  void             | 输 出 |  无
//------------------------------------------------------------------------
char *HexToStr(unsigned short *pbSrc, int nLen)
{
    int i;
    char strSrc[20];
    char *strDet = strSrc;

    for (i = 0; i < nLen; i++)
    {
        strSrc[i * 2] = pbSrc[i] >> 8;
        strSrc[i * 2 + 1] = pbSrc[i] & 0xff;
    }
    strSrc[nLen * 2] = '\0';
    return strDet;
}
char *HexToStr1(unsigned short *pbSrc, int nLen)
{
    int i;
    char strSrc[20];
    char *strDet = strSrc;

    for (i = 0; i < nLen; i++)
    {
        strSrc[i * 3] = pbSrc[i] / 10 + '0';
        strSrc[i * 3 + 1] = pbSrc[i] % 10 + '0';
        if (i < nLen - 1)
            strSrc[i * 3 + 2] = '-';
        else if (i == nLen - 1)
            strSrc[i * 3 + 2] = '\0';
    }

    return strDet;
}
//------------------------------------------------------------------------
//函 数 名 |  modbus_crc16
//------------------------------------------------------------------------
//函数功能 |  CRC校验
//------------------------------------------------------------------------
//输  入   |  uint8_t *data,uint16_t n,uint16_t *pcrc | 输 出 |  无
//------------------------------------------------------------------------
void modbus_crc16(uint8_t *data, uint16_t n, uint16_t *pcrc)
{
    uint16_t i, j, carry_flag, a;
    for (i = 0; i < n; i++)
    {
        *pcrc = *pcrc ^data[i];
        for (j = 0; j < 8; j++)
        {
            a = *pcrc;
            carry_flag = a & 0x0001;
            *pcrc = *pcrc >> 1;
            if (carry_flag == 1)
                *pcrc = *pcrc ^ 0xa001;
        }
    }
}
//------------------------------------------------------------------------
//函 数 名 |  add_crc16
//------------------------------------------------------------------------
//函数功能 |  CRC添加
//------------------------------------------------------------------------
//输  入   |  uint8_t *pucFrame, uint16_t usLen     | 输 出 |  int8_t
//------------------------------------------------------------------------
void add_crc16(uint8_t *data, uint16_t n, uint16_t *pcrc)
{
    uint16_t i, j, carry_flag, a;
    for (i = 0; i < n; i++)
    {
        *pcrc = *pcrc ^data[i];
        for (j = 0; j < 8; j++)
        {
            a = *pcrc;
            carry_flag = a & 0x0001;
            *pcrc = *pcrc >> 1;
            if (carry_flag == 1)
                *pcrc = *pcrc ^ 0xa001;
        }
    }
}
uint16_t usMBCRC16(uint8_t *pucFrame, uint16_t usLen)
{
    uint16_t crc = 0xffff;

    add_crc16(pucFrame, usLen, &crc);

    return crc;
}
//------------------------------------------------------------------------
//函 数 名 |  checkMBCRC16
//------------------------------------------------------------------------
//函数功能 |  CRC检查
//------------------------------------------------------------------------
//输  入   |  uint8_t *pucFrame, uint16_t usLen     | 输 出 |  int8_t
//------------------------------------------------------------------------
int8_t checkMBCRC16(uint8_t *pucFrame, uint16_t usLen)
{
    uint8_t *pucCRCLo = pucFrame + usLen - 1;
    uint8_t *pucCRCHi = pucFrame + usLen - 2;
    uint8_t crc_Hi, crc_Lo;

    uint16_t crc = 0xffff;

    add_crc16(pucFrame, usLen - 2, &crc);

    crc_Hi = (uint8_t)(crc >> 8);
    crc_Lo = (uint8_t)crc;

    if ((crc_Lo == *pucCRCLo) && (crc_Hi == *pucCRCHi))
    {
        return 0;
    }
    else
    {
        return -1;
    }

}

uint16_t CRC16_Check(const uint8_t *data, uint16_t len)
{
    uint16_t CRC16 = 0xFFFF;
    uint8_t state;
    for (uint16_t i = 0; i < len; i++)
    {
        CRC16 ^= data[i];
        for (uint16_t j = 0; j < 8; j++)
        {
            state = CRC16 & 0x01;
            CRC16 >>= 1;
            if (state)
            {
                CRC16 ^= 0xA001;
            }
        }
    }
    return CRC16;
}
/***********************************FIR滤波器*********************************************/
//const int BL = 12;
//const int16_t B[12] = {
//      120,    457,   1089,   1945,   2792,   3323,   3323,   2792,   1945,
//     1089,    457,    120
//};
// Length 代表采的点数，BLOCK_SIZE大于1小于你的采样点数即可，BL代表滤波阶数，inout,output,代表输入数据和存储输出数据的数组，B是滤波系数。
void FIR(int Length ,int  BLOCK_SIZE ,int BL ,float *input,float *output,float *B)
{
	uint32_t i;
	uint32_t blockSize = BLOCK_SIZE;
	uint32_t numBlocks = Length /BLOCK_SIZE;
	float State[BLOCK_SIZE + BL  - 1];
	float  *inputF32, *outputF32;
	arm_fir_instance_f32 S;
	inputF32 = &input[0];
 	outputF32 = &output[0];
	
  	arm_fir_init_f32(&S, BL , (float *)&B[0], &State[0], blockSize);
	
		for(i=0; i < numBlocks; i++)
		{
			arm_fir_f32(&S, inputF32 + (i * blockSize), outputF32 + (i * blockSize), blockSize);
			
		}
}


