/*
EMV数据结构解析
AIP 2字节 应用交互特征
	字节 1:
		bit 8: 1 = RFU
		bit 7: 1 = 支持SDA
		bit 6: 1 = 支持DDA
		bit 5: 1 = 支持持卡人认证
		bit 4: 1 = 执行终端风险管理
		bit 3: 1 = 支持发卡行认证
		bit 2: RFU (0)
		bit 1: 1 = 支持CDA
		字节2: RFU ("00")
			
AFL 4字节 应用文件定位器
    字节1:短文件标识符. SFCXXXXX
    字节2:文件中要读取的第一个记录的记录号
    字节3:文件中要读取的最后第一个记录的记录号
    字节4:从第一个记录开始的用于脱机数据认证的连续记录数
    	
AFLNUM 1字节.记录个数

TermInfo.TVR[5]	//终端验证结果
		b8  b7  b6  b5  b4  b3  b2  b1
	TVR[0]:		
		1	X	x	x	x	x	x	x	未进行脱机数据认证
		x	1	x	x	x	x	x	x	脱机静态数据认证失败
		x	X	1	x	x	x	x	x	IC卡数据缺失
		x	X	x	1	x	x	X	x	卡片出现在终端异常文件中
		x	X	x	x	1	x	X	x	脱机动态数据认证失败
		x	X	x	x	x	1	X	x	复合动态数据认证/应用密码生成失败
		x	X	x	x	x	x	0	x	RFU
		x	X	x	x	x	x	X	0	RFU
	TVR[1]:
		1	X	x	x	x	x	X	x	IC卡和终端应用版本不一致
		x	1	x	x	x	x	X	x	应用已过期
		x	X	1	x	x	x	X	x	应用尚未生效
		x	X	x	1	x	x	X	x	卡片不允许所请求的服务
		x	X	x	x	1	x	X	x	新卡
		x	X	x	x	x	0	X	x	RFU
		x	X	x	x	x	x	0	x	RFU
		x	X	x	x	x	x	X	0	RFU
	TVR[2]:
		1	X	x	x	x	x	x	x	持卡人验证失败
		x	1	x	x	x	x	x	x	未知的CVM
		x	X	1	x	x	x	x	X	PIN重试次数超限
		x	X	x	1	x	x	x	X	要求输入PIN，但密码键盘不存在或工作不正常
		x	X	x	x	1	x	x	X	要求输入PIN，密码键盘存在，但未输入PIN
		x	X	x	x	x	1	x	X	输入联机PIN
		x	X	x	x	x	x	0	X	RFU
		x	X	x	x	x	x	x	0	RFU
	TVR[3]:
		1	X	x	X	x	X	x	X	交易超过最低限额
		x	1	x	X	x	X	x	X	超过连续脱机交易下限
		x	X	1	X	x	X	x	X	超过连续脱机交易上限
		x	X	x	1	x	X	x	X	交易被随机选择联机处理
		x	X	x	X	1	X	x	X	商户要求联机交易
		x	X	x	X	x	0	x	X	RFU
		x	X	x	X	x	X	0	X	RFU
		x	X	x	X	x	X	x	0	RFU
	TVR[4]:
		1	X	x	x	x	X	x	X	使用缺省TDOL
		x	1	x	x	x	X	x	X	发卡行认证失败
		x	X	1	x	x	X	x	X	最后一次GENERATE AC命令之前脚本处理失败
		x	X	x	1	x	X	x	X	最后一次GENERATE AC命令之后脚本处理失败
		x	X	x	x	0	X	x	X	RFU
		x	X	x	x	x	0	x	X	RFU
		x	X	x	x	x	X	0	X	RFU
		x	X	x	x	x	X	x	0	RFU
		
TermInfo.TSI[2]:交易状态信息(TSI)
	TSI[0]:
		1	X	x	x	X	x	X	x	脱机数据认证已进行
		x	1	x	x	X	x	X	x	持卡人验证已进行
		x	X	1	x	X	x	X	x	卡片风险管理已进行
		x	X	x	1	X	x	X	x	发卡行认证已进行
		x	X	x	x	1	x	X	x	终端风险管理已进行
		x	X	x	x	X	1	X	x	脚本处理已进行
		x	X	x	x	X	x	0	x	RFU
		x	X	x	x	x	x	X	0	RFU
	TSI[1]:
		0	X	x	x	x	X	X	x	RFU
		x	0	x	x	x	X	X	x	RFU
		x	X	0	x	x	X	X	x	RFU
		x	X	x	0	x	X	X	x	RFU
		x	X	x	x	0	X	X	x	RFU
		x	X	x	x	x	0	X	x	RFU
		x	X	x	x	x	X	0	x	RFU
		x	X	x	x	x	x	X	0	RFU
		
CVM列表数据格式：
	字节1-4：金额X(二进制)
	字节5-8：金额Y(二进制)
	字节9:(CVM CODE)
		bit 8: 0=只有符合此规范的取值(如果不为1,说明有自定义的值)
		bit 7: 1=如果此CVM失败,应用后续的
			   0=如果此CVM失败,则持卡人验证失败
		bit 6-1:
		000000 = CVM失败处理
		000001 = 卡片执行明文PIN核对
		000010 = 联机加密PIN验证
		000011 = 卡片执行明文PIN核对+签名(纸上)
		000100 = EMV保留//V4.1修改成脱及加密的PIN核对
		000101 = EMV保留//V4.1修改成脱机加密的PIN核对+签名
		011110 = 签名(纸上)
		011111 = 不需CVM
		000110-011101 = 保留给加入的支付系统
		100000-101111 = 保留给各自独立的支付系统
		110000-111110 = 保留给发卡行
		111111 = RFU
		PBOC定义:
		100000 = 持卡人证件出示
	字节10(CVM Condition Code):
		00-总是
		01-如果是ATM现金交易
		02-如果不是ATM现金或有人值守现金或返现交易
		03-如果终端支持这个CVM
		04-如果是人工值守现金交易
		05-如果是返现交易
		06-如果交易货币等于应用货币码并且小于X值
		07-如果交易货币等于应用货币码并且大于X值
		08-如果交易货币等于应用货币码并且小于Y值
		09-如果交易货币等于应用货币码并且大于X值
		0A-7F:RFU
		80-FF:RFU 保留给各个支付系统
	下一个CVM用另外2个CVM码和CVM条件字节表示		
	
TermInfo.TermCapab[3]//	终端性能表 程序默认为 \xE0\xF8\xC8
	TermInfo.TermCapab[0]:字节1，卡片数据输入性能
		B8 B7 B6 B5 B4 B3 B2 B1 
		1  X  X  X  X  X  X	 X 手工键盘输入
		X  1  X  X  X  X  X	 X 磁条
		X  X  1  X  X  X  X	 X 接触式IC卡
		X  X  X  0  X  X  X	 X RFU
		X  X  X  X  0  X  X	 X RFU
		X  X  X  X  X  0  X	 X RFU
		X  X  X  X  X  X  0	 X RFU
		X  X  X  X  X  X  X	 0 RFU
	TermInfo.TermCapab[1]:字节2，CVM性能
		B8 B7 B6 B5 B4 B3 B2 B1 
		1  X  X  X  X  X  X	 X IC卡明文PIN验证
		X  1  X  X  X  X  X	 X 加密PIN联机验证
		X  X  1  X  X  X  X	 X 签名(纸)
		X  X  X  1  X  X  X	 X 脱机加密PIN
		X  X  X  X  1  X  X	 X 无需CVM
		X  X  X  X  X  0  X	 X RFU
		X  X  X  X  X  X  0	 X RFU
		X  X  X  X  X  X  X	 1 持卡人证件验证
	TermInfo.TermCapab[2]:字节3，安全性能
		B8 B7 B6 B5 B4 B3 B2 B1 
		1  X  X  X  X  X  X	 X 静态数据认证SDA
		X  1  X  X  X  X  X	 X 动态数据认证DDA
		X  X  1  X  X  X  X	 X 吞卡
		X  X  X  1  X  X  X	 X 复合数据认证/应用密码生成CDA
		X  X  X  X  0  X  X	 X RFU
		X  X  X  X  X  0  X	 X RFU
		X  X  X  X  X  X  0	 X RFU
		X  X  X  X  X  X  X	 0 RFU
	
TermInfo.TermAddCapab[5]//	附加终端性能表		
	//默认参数：xFF\x00\xF0\xB0\x01
	TermInfo.TermAddCapab[4]:字节1，交易类型性能
		B8 B7 B6 B5 B4 B3 B2 B1 
		1  X  X  X  X  X  X	 X 现金
		X  1  X  X  X  X  X	 X 商品
		X  X  1  X  X  X  X	 X 服务
		X  X  X  1  X  X  X	 X 返现
		X  X  X  X  1  X  X	 X 查询
		X  X  X  X  X  1  X	 X 转帐
		X  X  X  X  X  X  1	 X 付款
		X  X  X  X  X  X  X	 1 管理
	TermInfo.TermAddCapab[3]:字节2，交易类型性能
		B8 B7 B6 B5 B4 B3 B2 B1 
		1  X  X  X  X  X  X	 X 存款交易
		X  0  X  X  X  X  X	 X RFU
		X  X  0  X  X  X  X	 X RFU
		X  X  X  0  X  X  X	 X RFU
		X  X  X  X  0  X  X	 X RFU
		X  X  X  X  X  0  X	 X RFU
		X  X  X  X  X  X  0	 X RFU
		X  X  X  X  X  X  X	 0 RFU
	TermInfo.TermAddCapab[2]:字节3，终端数据输入性能
		B8 B7 B6 B5 B4 B3 B2 B1 
		1  X  X  X  X  X  X	 X 数字键
		X  1  X  X  X  X  X	 X 字母和特殊字符键
		X  X  1  X  X  X  X	 X 命令键
		X  X  X  1  X  X  X	 X 功能键
		X  X  X  X  0  X  X	 X RFU
		X  X  X  X  X  0  X	 X RFU
		X  X  X  X  X  X  0	 X RFU
		X  X  X  X  X  X  X	 0 RFU
	TermInfo.TermAddCapab[1]:字节4，终端数据输出性能
		B8 B7 B6 B5 B4 B3 B2 B1 
		1  X  X  X  X  X  X	 X 打印，给服务员
		X  1  X  X  X  X  X	 X 打印，给持卡人
		X  X  1  X  X  X  X	 X 显示，给服务员
		X  X  X  1  X  X  X	 X 显示，给持卡人
		X  X  X  X  0  X  X	 X RFU
		X  X  X  X  X  0  X	 X RFU
		X  X  X  X  X  X  1	 X 编码表10
		X  X  X  X  X  X  X	 1 编码表9
	TermInfo.TermAddCapab[0]:字节5，终端数据输出性能
		B8 B7 B6 B5 B4 B3 B2 B1 
		1  X  X  X  X  X  X	 X 编码表8
		X  1  X  X  X  X  X	 X 编码表7
		X  X  1  X  X  X  X	 X 编码表6
		X  X  X  1  X  X  X	 X 编码表5
		X  X  X  X  1  X  X	 X 编码表4
		X  X  X  X  X  1  X	 X 编码表3
		X  X  X  X  X  X  1	 X 编码表2
		X  X  X  X  X  X  X	 1 编码表1(中文编码)
		
TermInfo.TermType //终端类型 系统参数为22
	环境：					操作控制方
					金融机构	商户	持卡人
有服务员的：
		仅仅联机		  11         21       --
	有联机能力的脱机	  12		 22		  --
		仅仅脱机		  13         23       --

	自助的：
		仅仅联机		  14         24       34
	有联机能力的脱机	  15		 25		  35
		仅仅脱机		  16         26       36
备注：终端类型为'14','15','16'且具有现金支出能力(附加终端性能的字节1，“现金”位=‘1’)
	的终端被认为是ATM，其他类型的终端都不被认作ATM]
	
PDOL:tag 9F38
		指定在处理选项命令中终端送入卡片的数据,包括终端数据对象(标签和长度)
	
Readrecord数据用于脱机数据认证:
	1.对于SFI从1到10的文件,记录的TAG(70)和记录长度不用于脱机数据认证处理,其他响应数据域
	中的所有数据(SW1,SW2除外)都参与脱机数据认证
	2.对于SFI从11到30的文件,记录的TAG(70)和记录长度用于脱机数据认证处理,因而响应数据域
	中的所有数据(SW1,SW2除外)都参与脱机数据认证
	3.如果TAG不是'70',则认为脱机数据认证已经执行并失败,终端必须设置TSI的"脱机数据认证已执行位"
	以及TVR相应的"脱机静态数据认证失败位","脱机动态数据认证失败位"或"CDA失败位"
读出cardinfo数据后检查是否包含些必须的数据:(ICCDataTable_Stored.flagm=1)
	{"AppExpireDate",0,"\x5F\x24",255,3,1,47,1,0},	//应用失效日期
	{"AFL",0,"\x94\x00",0,252,0,51,1,0},			//AFL文件
	{"PAN",0,"\x5A\x00",0,10,2,357,1,0},			//主帐号
	{"CDOL1",0,"\x8C\x00",0,252,0,390,1,0},			//CDOL1
	{"CDOL2",0,"\x8D\x00",0,252,0,643,1,0},			//CDOL2 20
	

typedef struct {
	BYTE ASI;  //Application Selection Indicator.0-needn't match exactly(partial match up to the length);1-match exactly
	//应用选择指示符. = 1 指示终端上的AID与卡片上的AID是否完全匹配,(长度和内容都必须一样)
					  = 0.部分匹配,卡片AID的前面部分与AID相同,长度可以更长
	BYTE AIDLen;	//应用标识长度
	BYTE AID[16];//5-16	//应用标识的内容. AID = RID (应用提供商标识)+PIX(专用应用扩展)
	BYTE bLocalName;//If display app list using local language considerless of info in card.0-use card info;1-use local language.
	//是否用终端的应用名称
		= 1用终端的应用名称
		= 0用卡的应用名称
	BYTE AppLocalNameLen;	//终端应用名称的长度
	BYTE AppLocalName[16];	//终端应用名称的内容
}TERMAPP;

typedef struct{
	//BYTE* Name;
	//BYTE  Source;//0-ICC;1-Terminal
	BYTE  Tag[3];//Second byte '00' means only first one byte tag.add third byte to make int variable oven aligned.
	BYTE  Len1;  //Len1>Len2: fix len with Len2;Len1<Len2 and Len2!=255: Len1<= len <=Len2; Len2=255: len=Len1+Len2
	BYTE  Len2;
	BYTE  bAmt;//0- non numeric;1-numeric;2-compact numric
	unsigned int address;//var address 
	BYTE  flagM;//'1'--bit0: mandatory;bit1: SDA mandatory; bit2: DDA mandatory;
	BYTE  bExist;//0-not presented,1-have been existed.	
}DATAELEMENT;	//标签数据文件


SDA:静态数据认证用到的数据对象
	:
	标签		长度		值							格式
	 -			  5 		注册的应用提供商标识      	b
	 '8F'		  1			认证中心公钥索引			b
	 ‘90’		  Nca		发卡行公钥证书				b
	 '92'		  Ni-Nca+36 发卡行公钥的余项(如果有)	b
	 '9F32'		  1或3		发卡行公钥指数				b
	 '93'		  Ni		签名的静态应用数据			b
	 -			  变长		指明的静态数据				b
认证时必须包含这些TAG数据.否则认为脱机认证进行了且失败.
	静态数据认证步骤:
		1.判断认证需要的数据是否都存在,即以上TAG都exist
		2.由终端恢复认证中心公钥.
		过程:根据RID和公钥索引从终端的公钥里取其中一个,如果没匹配的认为
		脱机认证进行了且失败.
		3.由终端恢复发卡行公钥.
		过程:a.检查发卡行公钥证书和认证中心公钥模长度是否相同.
			 b.用认证中心公钥对发卡证书恢复,取出证书里的数据
			 c.检查恢复出来的数据是否正确,恢复的数据尾,数据头,证书格式,发卡
			   行标识,证书有效期,和发卡行算法标识
			 d.计算静态认证数据的哈希结果,并与恢复的哈希结果比较是否一致.
			 e.将恢复数据中的发卡行公钥模部分与余部分(如果有)组合成发卡行公钥
		4.签名静态应用数据的认证
		终端用发卡行公钥对签名的静态应用数据恢复，并进行哈希值比较,验证签名是否正确
		过程:a.终端检查签名静态应用数据与发卡行公钥模长度是否相同
			 b.终端利用发卡行公钥对签名的静态应用数据进行恢复
			 c.检查恢复数据的各项是否正确：恢复的数据尾，头，数据格式
			 d.终端依次连接从签名静态应用数据恢复出的数据、由AFL指定的用于脱机数据认证的	
			   记录数据、以及由静态数据认证标签列表表示的数据，并计算其哈希结果.
			 e.将计算的哈希结果与从签名静态应用数据恢复出的哈希结果相比较，一致则SDA成功  
具体数据格式见IC卡安全规范.
			 
			 
//从发卡行公钥证书恢复数据的格式
typedef struct{
	BYTE DataHead;		//'6A'恢复数据头
	BYTE CertFormat;	//'02'证书格式
	BYTE IssuID[4];		//主帐号最左面的3-8个数(右补F)发卡行标识
	BYTE ExpireDate[2];	//证书失效日期MMYY
	BYTE CertSerial[3];	//证书序列号
	BYTE HashInd;		//哈希算法标识
	BYTE IPKAlgoInd;	//发卡行公钥算法标识
	BYTE IPKLen;		//发卡行公钥的字节长度
	BYTE IPKExpLen;		//发卡行公钥指数的字节长度
	BYTE IPKLeft[212];	//发卡行公钥或公钥最左边的字节NCA-36不够右补BB
	BYTE HashResult[20];//哈希结果
	BYTE DataTrail;		//'BC'恢复数据结尾	
}IPK_RECOVER;

//从IC卡公钥证书恢复数据的格式
typedef struct{
	u8 DataHead;//'6A'		//恢复数据头
	u8 CertFormat;//'04'	//证书格式
	u8 AppPAN[10];			//主帐号(在右边补上'F')
	u8 ExpireDate[2];		//MMYY证书失效日期
	u8 CertSerial[3];		//证书序列号
	u8 HashInd;				//哈希算法标识
	u8 ICCPKAlgoInd;		//IC卡公钥算法标识
	u8 ICCPKLen;			//IC卡公钥长度
	u8 ICCPKExpLen;			//IC卡公钥指数长度
	u8 ICCPKLeft[206];//NI-42	//IC卡公钥或IC卡公钥的最左边字节
	u8 HashResult[20];		//哈希结果
	u8 DataTrail;			//'BC'恢复数据结尾	
}ICCPK_RECOVER;

//从签名的静态应用数据恢复数据的格式
typedef struct {	
	u8 DataHead;//'6A'			//格式头'6A'
	u8 DataFormat;//'03'		//签名数据格式'03'
	u8 HashInd;					//哈希算法标试'01'
	u8 DataAuthCode[2];			//数据验证代码"最后保存在9F45TAG中"
	u8 PadPattern[222];//NI-26	//填充字节
	u8 HashResult[20];			//结果
	u8 DataTrail;//'BC'			//'BC'恢复数据结尾
}SIGN_STAT_APPDATA_RECOVER;	

//从签名动态应用数据恢复的数据格式
typedef struct {
	u8 DataHead;//'6A'
	u8 DataFormat;//'05'
	u8 HashInd;//'01'
	u8 ICCDynDataLen;
	u8 ICCDynData[223];//LDD	<NIC-25
	u8 PadPattern[223];//NIC-LDD-25,padded with 'BB'
	u8 HashResult[20];		
	u8 DataTrail;//'BC'
}SIGN_DYN_APPDATA_RECOVER;
*/
/*****************************************************************
EMV 底层ICCard驱动及接口函数   2008/03/31  创建
*****************************************************************/
#ifndef _EMV_H_
#define _EMV_H_

#include <stddef.h>
#include <stdint.h>
#include "dllemvmaths.h" 

//#define PAYWAVECVN17SUP    (1<<2)  

#define ARM_ADS_GCC
#undef ARM_ADS_GCC

#define EMV_LEVEL2TEST    		//EMVLEVEL2送检程序编译开关
#undef  EMV_LEVEL2TEST			

#ifndef EMVB_DEBUG
// #define EMVB_DEBUG    //sxl?2023
#endif

//extern void emvb_printf(char *fmt,...);
//extern int memcmp(const void *buffer1,const void *buffer2,int count);
//extern void emv_emvb_printf(char *fmt,...);

#ifdef ARM_ADS_GCC
//#define printfemv emv_emvb_printf
#define ATTRIBUTE 
#else
#define ATTRIBUTE __attribute__((packed))
#define printfemv //emvb_printf
#endif


#ifndef TEMPTEST
//#define TEMPTEST
#endif

//#define HX_DEBUG
#ifndef SXL_DEBUG
// #define SXL_DEBUG
#endif
//#define TESTREADCARDTIME   //?2017
#ifndef SXL_DEBUG1
//#define SXL_DEBUG1
#endif

#define EMV_ENGLISH								 49
#define EMV_CHINESE								 50

#define MAG_LAST_FAIL_IC        0x92
#define MAG_NO_IC				    0x90
#define MAG_LAST_SUCCESS_IC		0x91

#define CARDTYPE_EMV 0x00
#define CARD_QPBOC   0x01
#define CARD_UPCARD  0x03
#define CARD_PAYPASS 0x08
#define CARD_PAYWAVE 0x09
#define CARD_EXPRESS 0x0A
#define CARD_DISCOVER 0x0B
#define CARD_PURE     0x0C

#define IC_SUCCESS				0x05
#define IC_FAIL					0x95
#define qPBOC_USED				0x07		//20110518 modify based on qPBOC spceification
#define MSD_USED				0x91		//20110514 FOR MSD
#define CLPBOC_USED             0x98


#define CONTACTLESSFAIL         0xF0        //非接卡交易失败


#define LOGTYPE_CAPDU  0x00
#define LOGTYPE_RAPDU  0x01
#define LOGTYPE_DEK    0x02
#define LOGTYPE_DET    0x03



#define LOGTYPE_STATUS_OK   0x00
#define LOGTYPE_STATUS_FAIL 0x01




#define MAXPAYPASSCCCTIMES 5

/*******************************************************
        2008-03-31 
修改信息:

定义返回的数据类型        2008-03-31 
修改信息:emv处理流程

********************************************************/
#define EMVTRANSINIT               9 //交易参数初始化
#define EMVAPPSELECT              10//建立应用列表
#define EMVCHOOSEAPP               11//应用选择
#define EMVINITAPP                12//应用初始化
#define EMVREADRECORD             13//读应用记录
#define EMVDATAAURH                 14//静态数据认证
#define EMVPROCESSRESTRICT         15//处理限制
#define EMVCARDHOLDERVERF          16//持卡人认证
#define EMVTERMRISKMANAGE          17//终端风险管理
#define EMVTERMIANALYS             18//终端行为分析
#define EMVTRANSPROCESS            19//交易处理
#define EMVTRANSANALY               20
#define EMVDEALBAGDATA              21
#define EMVSENDBAG                  22
#define EMVFINALSELECT               23  //应用最终选择
#define EMVUSERSELECTAPP             24
#define EMVRESELECTAPP              25  //重新选择应用
#define EMVCOMPLETETRANS            26  //EMV完成交易
#define EMVPRECOMPLETETRANS         27
#define EMV_TRANSCOMPLETEPROMAT    29   //交易完成提示
#define EMVIUPORUPDATEFINALSELECT  30
#define EMVIUPPROCESS              31
#define EMVUPDATEPROCESS           32
/*******************************************************
定义返回的数据类型        2009-07-03 huxiang
修改信息:qPBOC处理流程

********************************************************/
#define qPBOCPRETRANS               30 //预交易处理
#define qPBOCDETECTCARD             31 //检测卡片
#define qPBOCSELECTAPP              32 //选择应用
#define ECREADECDATA                33 //读取EC应用数据
#define ECGETECBALANCE              34 //交易结束后得到电子现金余额
#define INPUTECPIN                  35 //电子现金超阈值后需要输入PIN
#define PAYPASSRRP                  36
#define DEKBEFOREREADRECORD         37

#define EMVREQUESTAMOUNT				50
#define EMVREQUESTOFFPIN				51
#define EMVREQUESTPIN					52
#define EMVREQUESTSENDBAG				53
#define EMVREQUESTECPIN					54


#define PAYPASS_CHECKAVN                70
#define PAYPASS_COMPUTECRYPTOCHECKSUM   71
#define PAYPASS_ODAMETHODSELECT         72

#define PAYWAVE_DISPLAY                 73
#define PAYWAVEDETECTCARD               74
#define PAYPASSONLINEPIN                75
#define PAYWAVE_MULTICARD               76
#define PAYWAVE_MULTICARD_DETECTEDCARD  77

#define PAYPASS_PREGETACBALANCEREAD 78
#define PAYPASS_MSCHECKCVM          79
#define PAYPASS_DEALDATAAUTHAFTERGAC 80
#define PAYPASS_GETACBALANCEREAD     81
//#define PAYPASS_POSTGENACPUTDATA     82


/*******************************************************
定义返回的数据类型        2008-03-31 
修改信息:

********************************************************/
#define APPSEL_PSEFOUND		2
#define APPSEL_PSENOTFOUND  3
#define RESELECT			4
#define OK_AddOfflineAdvice 5

#define ERR_EMV_NoBatchData     21
#define ERR_EMV_ScriptLen		  22
#define ERR_EMV_ScriptReturn    23
#define ERR_EMV_ScriptFormat    24
#define ERR_EMV_TermDataMissing 25
#define ERR_EMV_ComOpen         26
#define ERR_EMV_ComSend         27
#define ERR_EMV_ComRecv         28
#define ERR_EMV_MsgData         29
#define ERR_EMV_IssuerAuthen    30
#define ERR_EMV_FileSys         31
#define ERR_EMV_SendAuthRQ      32
#define ERR_EMV_SendReconci     33

#define ERR_EMV_IccDataFormat   34
#define ERR_EMV_IccCommand      35
#define ERR_EMV_IccReturn		  36
#define ERR_EMV_NoAppSel        37
#define ERR_EMV_IccDataMissing  38
#define ERR_EMV_IccDataRedund   39
#define ERR_EMV_AppReselect     40
#define ERR_EMV_GetChallenge    41
#define ERR_EMV_CVRFail         42
#define ERR_EMV_CVRNoSupport    43
#define ERR_EMV_InterAuth       44
#define ERR_EMV_InputCancel     45
#define ERR_EMV_PSENoMatchApp   46
#define ERR_EMV_ListNoMatchApp  47
#define ERR_EMV_NotAccept		   48
#define ERR_EMV_EmvDataFormat   49
#define ERR_EMV_CancelTrans     50
#define ERR_EMV_CardBlock       51 //added on Oct 10,2003
#define ERR_EMV_CDADifferCID    52 //added on May 25,2004


#define ERR_CANCEL				53
#define ERR_APP_TIMEOUT  	   	54
#define EMV_FAIL			55
#define ERR_NEEDMAGCARD 56	//GAC时候返回的是6985
#define ERR_BLOCKORFORMATERR 57
#define EMV_PARSESUC          58     // 解析成功
#define EMV_APPBLOCK          59
#define EMV_EXTRACTMATCH      60
#define EMV_PARTICALMATCH     61
#define EMV_NOTMATCH           62
#define EMV_USERSELECT         63    //提供应用列表给用户选择
#define ERR_EMVINITAPP_NOTACCEPED 64
#define EMV_REQUESTPLAINTEXTPIN   65 //EMV请求明文PIN
#define EMV_REQUESTONLINEENCPIN   66 //请求联机加密PIN
#define EMV_REQUESTOFFENCPIN      67 //请求脱机加密PIN
#define EMV_OFFLINEPINSUC         68 //脱机密码正确
#define EMV_OFFLINEPINERR         69 //脱机密码错误
#define EMV_TRY_AGAIN_PIN        70 //请重试的
#define EMV_LAST_PIN_TRY          71 //最后一次
#define EMV_APPSELECTTRYAGAIN     72 //重选应用
#define EMV_APPSELECTTRYAGAINSUC  73 
#define EMV_SHOWRANDNUM            74
#define EMV_ONLINEWAIT             75
#define EMV_NEEDREFER              76  //需要REFER
#define EMV_NEEDREVERSAL           77 //需要发送冲正
#define EMV_APPROVED                78 //交易批准
#define EMV_DECLINED                79//交易拒绝
#define EMV_TRANS_COMPLETED        80//交易完成
#define EMV_REQUESTAMOUNT          81//请求输入金额
#define EMV_VERIFYIDCARD          82 //PBOC证件认证
#define EMV_DISPEMVRECORD         83 //显示交易记录
#define EMV_RETURNDISPLAYLOG      84//显示完交易日志返回
#define EMV_NORECORD               85//没有交易日志
#define EMV_READLOGEND             86//读交易日志结束
#define ERR_EMV_CDADifferCIDTC    87//CDA TC
#define ERR_EMV_CDAFORMAT          88//CDA TC时格式不对
#define ERR_EMV_CVRFailALWAYS      89//CVR FAIL
#define EMV_SELECTNEXTDDF          90 //要去读下一个DDF
#define EMVENC_LAST_PIN_TRY          91 //OFFLINE ENC 
#define EMVENC_TRY_AGAIN_PIN         92//OFFLLINE ENC
#define ERR_EMV_InputERROR           93

#define EMVSTOPTRANS             96 // 22.03.16
#define EMV_NEEDSENDCOMMAND      97
#define EMVERRDEAL                98//交易错误处理
#define EMVTERMINATEDEAL         99//交易失败处理
#define TRANS_ONLINE_APPROVE     100
#define TRANS_ONLINE_DECLINE     101
#define EMVTRANS_COMPLETE        102
#define TRANS_OFFLINE_APPROVE    103
#define TRANS_OFFLINE_DECLINE    104
#define TRANS_TERMINATE_TRANS_ERR 105
#define TRANS_TERMINATE_TRANS_NOTACCEPT 106
#define TRANS_EMV_TRANS_COMPLETED  107
#define EMV_ICCGETPAN              108
#define EMV_COUNTFLOORLIMIT        109
#define qPBOC_READRECORD         110//qPBOC读卡记录数据
#define qPBOC_USEMSD             111 //使用MSD处理
#define qPBOC_USEPBOC            112 //使用PBOC处理
#define qPBOC_APPEFFECT          113 //应用尚未生效
#define qPBOC_APPEXPIRED         114 //应用失效
#define EC_NOTSUPPORT            115 //该卡是纯电子现金卡，不支持该功能
#define EC_QUANCUNERR            116 //圈存错误 //huxiang add 091127
#define EMV_NOECTRADE            117
#define qPBOC_RESTARTRANDE       118

#define PAYWAVE_DISPMESSAGE      120
#define PAYWAVE_PAYWAVEIUP       121
#define PAYPASS_CCCWAIT          122
#define PAYPASS_PREDEALFAILED    123
#define PAYPASS_ENDAPPLICATION   124
#define PAYPASS_ERRICCRETURN     125
#define PAYPASS_CCCERR           126
#define PAYPASS_CCCWAITERR       127  //这里是从reset 开始吗
#define PAYWAVE_DETECTEDOTHERMODE 128
#define OUTCOME_TRYANOTHERMODE    129

#define qPBOC_READAIDPARAMETERS   169
#define qPBOC_OTHERAPCARD         170
#define qPBOC_RESETCOMMAND        171
#define qPBOC_RESETFAIL           172
#define qPBOC_DETECTCARDOVERTIME  173
#define qPBOC_MULTICARD           174
#define qPBOC_OTHERERR            175
#define qPBOC_COMPLETE            176
#define qPBOC_RECEIVEDOVERTIME    177
#define qPBOC_READCARDERR         178
#define qPBOC_RECEIVEBAGERR       179
#define PAYPASS_READAFTERBALANCEOK 	  180  //jiguang 
#define PAYPASS_RESELECTAPP	  181  //jiguang add
#define ERR_EMV_IccCommandERR      182
#define PAYPASS_DEALWAIT           183
#define PAYPASS_PARSEERR 184
#define PAYPASS_CARDDATAMISSING 185
#define PAYPASS_CARDDATAERR     186
#define PAYPASS_SW1SW2ERR       187
#define PAYPASS_PHONECCCPCIIONLYE 188
#define PAYPASS_DECLINED           189
#define ERR_LASTRECORD             190
#define QPBOC_GETBALANCERETURN       191
#define QPBOC_BLACKLISTCARD          192
#define PAYWAVE_INTERCARD            193
#define PAYEAVE_DOUBLEDIP            194
#define PAYPASSIDSWRITEERR           195
#define PAYPASSIDSREADERROR          196
#define PAYWAVETRADEERR              197
#define ERR_EMV_Miss_70_tmplate      198
#define OUTCOME_ENDAPPLICATION       199
#define EMV_NEEDDOCVMVERIFY          200
#define OUTCOME_TRYAGAIN             201
#define MOBILECVM_UNSUCC_NOTPRERESTART 202
#define OUTCOME_USEANOTHERCARD         203
#define OUTCOME_LOOKYOURHANDSET        204
#define OUTCOME_AUTHENYOURDEVICE       205
#define ISSUER_REQUEST_ONLINEPIN       206
#define CANDIDATELIST_PARITIALSELECT   207
#define OUTCOME_REQANOTHERPAYMENT      208
#define OUTCOME_COMPLETEONERROR        209
#define OUTCOME_ERRREACTIVATION        210
#define APPSELECT_APPBLOCK_EXTRACTMATCH          211
#define APPSELECT_APPBLOCK_PARTICALMATCH         212


/*******************************************************
标签表       2008-03-31 
修改信息:

********************************************************/
//card variable
#define TermDataBase   100




#define MV_AppCrypt				0
#define	MV_AppCurcyCode			1
#define	MV_AppCurcyExp			2
#define	MV_AppDiscretData		3
#define	MV_AppEffectDate		4
#define	MV_AppExpireDate		5
#define	MV_AFL					6
#define	MV_ICC_AID				7
#define	MV_AIP					8
#define	MV_AppLabel				9
#define	MV_AppPreferName		10
#define	MV_PAN					11
#define	MV_PANSeqNum			12
#define	MV_AppPriority			13
#define	MV_AppReferCurcy		14
#define	MV_AppReferCurcyExp		15
#define	MV_ATC					16
#define	MV_AUC					17
#define	MV_ICC_AppVer			18
#define	MV_CDOL1				19
#define	MV_CDOL2				20
#define	MV_CardholderName		21
#define	MV_CardholderNameExt	22
#define	MV_CVMList				23
#define	MV_ICCAPKI				24
#define	MV_CryptInfoData		25
#define	MV_DataAuthenCode		26
#define	MV_DFName				27
#define	MV_DDFName				28
#define	MV_DDOL					29
#define	MV_ICCDynNum			30
#define	MV_ICCPIN_EPKCert		31
#define	MV_ICCPIN_EPKExp		32
#define	MV_ICCPIN_EPKRem		33
#define	MV_ICCPKCert			34
#define	MV_ICCPKExp				35
#define	MV_ICCPKRem				36
#define	MV_IACDenial			37
#define	MV_IACOnline			38
#define	MV_IACDefault			39
#define	MV_IssuAppData			40
#define	MV_ICTI					41
#define	MV_IssuCountryCode		42
#define	MV_IPKCert				43
#define	MV_IPKExp				44
#define	MV_IPKRem				45
#define	MV_LangPrefer			46
#define	MV_LOATCReg				47
#define	MV_LCOL					48
#define	MV_PINTryCount			49
#define	MV_PDOL					50
#define	MV_ServiceCode			51
#define	MV_SignDynAppData		52
#define	MV_SignStatAppData		53
#define	MV_SDATagList			54
#define	MV_Track1Discret		55
#define	MV_Track2Discret		56
#define	MV_Track2Equivalent		57
#define	MV_TDOL					58
#define	MV_UCOL					59
#define	MV_IssuerURL			60
#define	MV_VLPAvailableFund		61
#define	MV_VLPIssuAuthorCode	62
//lechan 2005-12-26 16:09
#define MV_CardholderIdType 63
#define MV_CardholderIdNo 64
//huxiang  add for qPBOC
#define MV_CardTransPredicable  65
#define MV_UNPREDICTUDOL        66
#define MV_OffAmountDisplay     67
#define MV_PAYWAVEFFI           68

#define MV_PAYPASSTRACK2DATA    73
#define MV_PAYPASSPUNATCTRACK2  74
#define MV_PAYPASSPCVC3TRACK2   75
#define MV_PAYPASSNATCTRACK2    76

#define MV_PAYPASSCVC3TRACK1    77
#define MV_PAYPASSNATCTRACK1    78
#define MV_PAYPASSTRACK1DATA    79
#define MV_PAYPASSCVC3TRACK2    80
#define MV_PAYPASSPCVC3TRACK1   81
#define MV_PAYPASSPUNATCTRACK1  82
#define MV_PAYWAVEAPD           83
#define MV_PAYPASSMAGVER        84

#define MV_PAYPASSPREBALANCE		85   //jiguang 20121220
#define MV_PAYPASSDRDOL		86	 //jiguang 20121221
#define MV_PAYPASSPOSCII 	87	 //jiguang 20121221
#define MV_PAYPASSPOSTBALANCE 88  //jiguang 
#define MV_PAYPASSAPPCAPINFO  89

//other variable needed for host-terminal message
//#define MV_MessageType			80
//#define MV_EncPINData			81
//#define MV_IssuAuthenData		82
//#define MV_IssuScript			83
//#define MV_IssuScriptResult		84
//#define MV_CAPK                 85
//#define MV_ExceptFile           86

//terminal variable
#define	MV_AcquireID			100
#define	MV_TermCapab			101
#define	MV_TermAddCapab			102
#define	MV_IFDSerial			103
#define	MV_TermID				104
#define	MV_MerchCateCode		105
#define	MV_MerchID				106
#define	MV_TermCountryCode		107
#define	MV_TRMData				108
#define	MV_TermType				109
#define	MV_TermAppVer			110
#define	MV_TransCurcyCode		111
#define	MV_TransCurcyExp		112
#define	MV_TransReferCurcyCode	113
#define	MV_TransReferCurcyExp	114
#define	MV_TACDenial			115
#define	MV_TACOnline			116
#define	MV_TACDefault			117
#define	MV_TransType			118
#define	MV_TransTypeValue		119
#define	MV_VLPTransLimit		120
#define	MV_VLPTACDenial			121
#define	MV_VLPTACOnline			122
#define	MV_VLPTACDefault		123
#define	MV_Language				124
#define	MV_bTermDDOL			125
#define	MV_bForceAccept			126
#define	MV_bForceOnline			127
#define	MV_bBatchCapture		128
#define	MV_bTermSupportVLP		129
#define	MV_MaxTargetPercent		130
#define	MV_TargetPercent		131
#define	MV_TermDDOL				132
#define	MV_TermTDOL				133
#define	MV_MerchNameLocate		134
#define	MV_TransLogMaxNum		135
#define	MV_Threshold			136
#define	MV_TermFloorLimit		137
#define	MV_AmtTrans				138
#define	MV_AmtNet				139
#define	MV_BatchTransNum		140
#define	MV_TransNum				141
#define	MV_TransIndex			142
#define	MV_TransSeqCount		143
#define	MV_AmtAuthorBin			144
#define	MV_AmtAuthorNum			145
#define	MV_AmtOtherBin			146
#define	MV_AmtOtherNum			147
#define	MV_AmtReferCurrency		148
#define	MV_TERM_AID				149
#define	MV_AuthorCode			150
#define	MV_AuthorRespCode		151
#define	MV_CVMResult			152
#define	MV_POSEntryMode			153
#define	MV_PIN					154
#define	MV_TVR					155
#define	MV_TSI					156
#define	MV_VLPIndicator			157
#define	MV_TransDate			158
#define	MV_TransTime			159
#define	MV_TCHashValue			160
#define	MV_UnpredictNum			161
#define	MV_IssuerAuthenData		162
#define MV_TransCateCode        163


//lechan 2006-1-7 11:45上午
#define MV_TradeType	164
#define MV_Script71Data 165
#define MV_Script72Data 166
#define MV_ScriptResult 167
#define MV_MerchantName	168
//huxiang add for qPBOC
#define MV_TermTransPredicable  169
#define MV_paypassMerchantCustomData 170
#define MV_OffSpendAmount       171
#define MV_FormFactIndicator    172
#define MV_CustomerExclusiveData 173

//jiguang add for Paypass ver3.0.1 20121217
/**************User Interface Request Data********************/
#define UIRD_MessageIdentifier 0
#define UIRD_Status 1
#define UIRD_HoldTime 2
#define UIRD_LanguagePreference 5
#define UIRD_ValueQualifier 13
#define UIRD_Value 14
#define UIRD_CurrencyCode 20
//========Message  Identifier========
#define MI_CARDREADOK 0x17
#define MI_TRYAGAIN 0x21
#define MI_APPROVED 0x03
#define MI_APPROVEDSIGN 0x1A
#define MI_DECLINED 0x07
#define MI_ERROROTHERCARD 0x1C
#define MI_INSERTCARD 0x1D
#define MI_SEEPHONE 0x20
#define MI_AUTHORISINGPLEASEWAIT 0x1B
#define MI_CLEARDISPLAY 0x1E
//===========Status============
#define Status_NOTREADY 0x00
#define Status_IDLE 0x01
#define Status_READYTOREAD 0x02
#define Status_PROCESSING 0x03
#define Status_CARDREADSUCCESSFUL 0x04
#define Status_PROCESSINGERROR 0x05
//============Value Qualifier==========
#define VQ_NONE 0x00
#define VQ_AMOUNT 0x10
#define VQ_BALANCE 0x20

/**************Error Indication********************/
#define EI_L1 0
#define EI_L2 1
#define EI_L3 2
#define EI_SW12 3
#define EI_MsgOnError 5
//===========L1============
#define L1_OK 0x00
#define L1_TIMEOUTERROR 0x01
#define L1_TRANSMISSIONERROR 0x02
#define L1_PROTOCOLERROR 0x03
//==========L2=============
#define L2_OK 0x00
#define L2_CARDDATAMISSING 0x01
#define L2_CAMFAILED 0x02
#define L2_STATUSBYTES 0x03
#define L2_PARSINGERROR 0x04
#define L2_MAXLIMITEXCEEDED 0x05
#define L2_CARDDATAERROR 0x06
#define L2_MAGSTRIPENOTSUPPORTED 0x07
#define L2_NOPPSE 0x08
#define L2_PPSEFAULT 0x09
#define L2_EMPTYCANDIDATELIST 0x0A
#define L2_IDSREADERROR 0x0B
#define L2_IDSWRITEERROR 0x0C
#define L2_IDSDATAERROR 0x0D
#define L2_IDSNOMATCHINGAC 0x0E
#define L2_TERMINALDATAERROR 0x0F
//===========L3============
#define L3_OK 0x00
#define L3_TIMEOUT 0x01
#define L3_STOP 0x02
#define L3_AMOUNTNOTPRESENT 0x03

/**************Outcome Parameter Set********************/
#define OPS_Status 0
#define OPS_Start 1
#define OPS_OnlineResponseData 2
#define OPS_CVM 3
#define OPS_SetBit 4
#define OPS_AlternateInterfacePreference 5
#define OPS_FieldOffRequest 6
#define OPS_RemovalTimeout 7
//============Status=============
#define Status_APPROVED 0x10
#define Status_DECLINED 0x20
#define Status_ONLINEREQUEST 0x30
#define Status_ENDAPPLICATION 0x40
#define Status_SELECTNEXT 0x50
#define Status_TRYANOTHERINTERFACE 0x60
#define Status_TRYAGAIN 0x70
//===============Start===========
#define Start_A 0x00
#define Start_B 0x10
#define Start_C 0x20
#define Start_D 0x30
//==============CVM===========
#define Cvm_NOCVM 0x00
#define Cvm_OBTAINSIGNATURE 0x10
#define Cvm_ONLINEPIN 0x20
#define Cvm_CONFIRMATIONCODEVERIFIED 0x30

/*******************************************************
emvtask      2008-03-31 
修改信息:

********************************************************/
#define EMVNONE 0
#define EMVMAINFACE 1	//主界面状态
#define EMVREADLOG 2	//设置菜单里读交易日志
#define MAGTRADE 3
#define EMVHAVECARDIN 4
#define EMVREADLOGCARDIN 5
#define WAITOUTCARD   6
/*******************************************************
定义对错       2008-03-31 
修改信息:

********************************************************/
#define EMV_OK					0
#define EMV_ERR					1
#define EMV_OTHER              2

/*******************************************************
支持用户选择应用      2008-03-31 
修改信息:

********************************************************/
#define bProvideConfirm  1
/*******************************************************
ASI列表匹配       2008-03-31 
修改信息:

********************************************************/
#define PARTIAL_MATCH  0
#define EXACT_MATCH    1

/*******************************************************
EMV卡座号      2008-03-31 
修改信息:

********************************************************/
/*******************************************************
发给EMV卡的命令格式错      2008-03-31 
修改信息:

********************************************************/
#define COMMANDERR 0xAA	
#define COMMTIMEOUT 0xBB




/*******************************************************
发给EMV卡的命令格式错      2008-03-31 
修改信息:

********************************************************/
#define typePDOL	0
#define typeCDOL1	1
#define typeCDOL2	2
#define typeDDOL	3
#define typeTDOL	4
#define typeDRDOL   5
#define typeDSDOL   6

#define GenerateAC1  1
#define GenerateAC2  2


/*******************************************************
交易类型      2008-03-31 
修改信息:

********************************************************/

typedef enum
{
    TRANS_TYPE_PURCHASE = 0,
    TRANS_TYPE_CASH = 1,
    TRANS_TYPE_ADJUSTMENT = 2,
    TRANS_TYPE_PURCHASE_WITH_CASHBACK = 9,
    TRANS_TYPE_CASH_DISBURSEMENT = 0x17,
    TRANS_TYPE_REFUND = 0x20,
    TRANS_TYPE_CASHCASHDEPOSIT = 0x21,
    TRANS_TYPE_BALANCE_INQUIRY = 0x31,
    TRANS_TYPE_IGNORE = 0xFF
}ICC_TRANS_TYPE;


#define CASH        TRANS_TYPE_CASH
#define GOODS       TRANS_TYPE_PURCHASE
//#define SERVICE     2
#define CASHBACK    TRANS_TYPE_PURCHASE_WITH_CASHBACK
#define REFUND      TRANS_TYPE_REFUND
#define CASHDEPOSIT TRANS_TYPE_CASHCASHDEPOSIT
/*******************************************************
CVR RESULT      2008-03-31 
修改信息:

********************************************************/
#define CVR_UNKNOWN		0
#define CVR_FAIL		1
#define CVR_SUCCESS		2


/*******************************************************
应用类型      2008-03-31 
修改信息:

********************************************************/
#define EMVTYPE   0
#define PBOCTYPE  1
#define qPBOCTYPE 2
#define MSDTYPE   3
#define PAYPASSAPP   0
#define PAYWAVEAPP   1
#define EMVAPP       2
#define EXPRESSPAYAPP  3
#define DISCOVERPAYAPP 4
#define PUREAPP        5

typedef enum
{

    ICC_KERNEL_ID_0_EMV = 0,
    ICC_KERNEL_ID_2_PAYPASS = 2,
    ICC_KERNEL_ID_3_PAYWAVE = 3,
    ICC_KERNEL_ID_4_AMEX = 4,
    ICC_KERNEL_ID_5_JCB =  5,
    ICC_KERNEL_ID_6_DISCOVER =  6,
    ICC_KERNEL_ID_7_UNIONPAY =  7,
    ICC_KERNEL_ID_9_PURE     = 9,
    ICC_KERNEL_ID_43_MIR     = 43
}ICC_KERNEL_ID;

/*******************************************************
持卡人认证进行到的步骤      2008-03-31 
修改信息:

********************************************************/
#define CARDHOLDERVER_INIT 0
#define CARDHOLDERVER_ANALY 1
#define CARDHOLDERVER_PERFORM  2


#define VERIFYSTEP_INIT  0
#define VERIFYSTEP_PLAINTEXTPIN 1
#define VERIFYSTEP_ENCONLINEPIN 2
#define VERIFYSTEP_ENCOFFLINEPIN 3
#define VERIFYSTEP_VERIFYIDCARD  4
#define VERIFYSTEP_PINERR         5
#define VERIFYSTEP_GETCHANLLENGE 6


//#define PINPAD_VALID 1


//........Analyse.c
#define OFFLINE 10
#define ONLINE  11
#define DENIAL  13

//transaction result
#define SWITCH				9
#define OFFLINE_APPROVE		10
#define OFFLINE_DECLINE		11
#define ONLINE_APPROVE		12
#define ONLINE_DECLINE		13
#define ONLINE_WAIT			14	//lechan 2006-8-12 17:14
#define TERMINATE_TRANS_ERR   15
#define TERMINATE_TRANS_NOTACCEPT 16 //需要显示NOT ACCEPT,并终止交易
#define FINAL_ONLINEAPPROVE        17
#define FINAL_ONLINEDECLINE        18
#define FINAL_ONLINEERRCODE        19
#define FINAL_ONLINEERRBACK        20
#define FINAL_PAYPASSUSEOTHERMODE  21
#define ONLINE_RESULTUNKNOW        22
#define DEFERRED_ONLINE_APPROVE    23


#define CryptType_TC      10
#define CryptType_ARQC    11
#define CryptType_AAR     12
#define CryptType_AAC     13


#define EMVRMAINACC  1
#define EMVRTRADEAMOUNT 12
#define INDEXLEN  128

#define ICC_REFER         0
#define ISSUER_REFER	  1


#define TRANSLOGMAXNUM 38

#define NORMALSALE 0
#define CASHBACKSALE 1


/**********************************
发送命令的结构
***********************************/
/*
#define EMVFIRST 0
#define WAITCARDDATA 1
#define WAITCARDDATA1 2
#define WAITCARDDATA2 3
#define WAITCARDDATA3 4
#define WAITCARDDATA4 5
#define WAITCARDDATA5 6
#define WAITCARDDATA6 7
#define WAITCARDDATA7 8
#define WAITCARDDATA8 9
#define WAITCARDDATA9 10
#define WAITCARDDATA10 11
#define WAITCARDDATA11 12
#define WAITCARDDATA12 13
#define WAITCARDDATA13 14
#define WAITCARDDATA14 15
#define WAITCARDDATA15 16
#define WAITCARDDATA16 17
#define WAITCARDDATA17 18
#define WAITCARDDATA18 19
*/




#define MAXSCRIPTLEN 128



//display-string macro definition
#define VERSION_INFO                            0
//standard message:0x01-0x13.
#define AMOUNT									  1
#define AMOUNT_OK								  2
#define APPROVED                                 3
#define CALL_YOUR_BANK                           4
#define CANCEL_OR_ENTER                           5
#define CARD_READ_ERROR                           6
#define DECLINED								  7
#define ENTER_AMOUNT                              8
#define ENTER_PIN                                 9
#define INCORRECT_PIN                            10
#define INSERT_CARD                              11
#define NOT_ACCEPTED							 12
#define PIN_OK									 13
#define PLEASE_WAIT								 14
#define PROCESSING_ERROR                         15
#define REMOVE_CARD                              16
#define USE_CHIP_READ                            17
#define USE_MAG_STRIPE                           18

//main and setup menu title
#define UPDATE_PARA							     20
#define BATCH_UP								 21
#define PRINT_RECEIPT                            22

#define SET_SYSTIME								 30
#define SET_TIDMID								 31
#define SELECT_LANGUAGE                          32
#define SET_TAC									 33
#define SET_TRMPARA								 34
#define SET_TRANSTYPE                            35
#define SET_VLPPARA								 36



#define TRANS_REFUSED                            40
#define BYPASS_REFERRAL                          41
#define ACCEPT_TRANS							 42
#define DECLINE_TRANS							 43
#define FORCE_ONLINE							 44
#define TITLE_APP_SELECT                         45
#define MAGCARD_READ_ERROR                       46
#define EMV_LEVEL2_TEST                          47
#define SAND_TECH_LTD							 48
#define EMV_ENGLISH								 49
#define EMV_CHINESE								 50
#define SETUP_DATE                               51
#define YYMMDD									 52
#define OLD_FL									 53
#define NEW_FL									 54
#define SETUP_TIME                               55
#define HHMM									 56
#define TERMINAL_ID								 57
#define OLD_ID									 58
#define NEW_ID                                   59
#define MERCHANT_ID								 60
#define TAC_DENIAL								 61
#define TAC_ONLINE								 62
#define TAC_DEFAULT								 63
#define OLD_TAC									 64
#define NEW_TAC									 65
#define FLOOR_LIMIT								 66
#define THRESHOLD								 67
#define TP										 68
#define MTP										 69
#define NEED_PIN								 70
#define ENTER_FOR_YES							 71
#define CANCEL_FOR_NO							 72
#define NO_APP_TRANS							 73
#define POSPRN_NO_PAPER							 74
#define PRN_POSPRINTING							 75
#define PUT_ON_BASE								 76
#define PRN_ERROR								 77
#define NO_BATCH_DATA                            78
#define ONLINE_ERROR							 79
#define READ_TRACK1_OK							 80
#define READ_TRACK2_OK							 81
#define READ_TRACK3_OK							 82
#define BATCH_UP_OK								 83
#define TRANS_COMPLETED                          84
#define TRANS_TERMINATED                         85
//#define DIALING									 86
#define SERVICE_NOT_ALLOWED                      87
#define TITLE_TRANS_TYPE						 88
#define EMV_TRY_AGAIN                                89
#define WAIT_FOR_PIN                             90
#define STR_VLP									 91
#define VLP_TRANS_LIMIT							 92
#define LAST_PIN_TRY							 93
#define TRANS_AMOUNT							 94
#define CASHBACK_AMOUNT				 95
#define PBOC_VER				96
#define INITEMV_SYSDATA				97
#define APP_BLOCK	98
#define CARD_READ_TIMEOUT 99
#define CARD_qPBOC_IN 							 100
#define TERM_CVMNOSUPPORT						 101 
#define CARD_qPBOC_OUT 							 102
#define CARD_USEMSD                              103
#define CARD_USEPBOC                             104



//PAYPASS selected mode
#define PAYPASS_SELECTED_MODE_C 0x20


/*******************************************************
基本结构        2008-03-31 
修改信息:

********************************************************/
//1．1.1 命令APDU格式
typedef struct{
   	unsigned char   Command[4]; 
   	unsigned short  Lc;
   	unsigned char   DataIn[300];
   	unsigned short  Le;
	unsigned char EnableCancel;
	//unsigned char EnableDET;
}APDU_SEND;


//1．1.2 应答APDU格式
typedef struct{
	unsigned char  ReadCardDataOk;
	unsigned short LenOut; 
   	unsigned char  DataOut[300];
   	unsigned char  SWA;
   	unsigned char  SWB;
}APDU_RESP;


//1.1.3 卡状态
typedef struct{
	unsigned char  RxState;
   	unsigned char  RxStateT;
}CARD_STATE;









/*******************************************************
应用选择结构        2008-03-31 
修改信息:
********************************************************/
//1．2．1 卡文件选择应答文件格式
typedef struct {
	unsigned char Type; 
	unsigned char DFNameExist;
	unsigned char DFNameLen;
	unsigned char DFName[16]; 
	unsigned char FCIPropExist;
	unsigned char SFIExist;
	unsigned char SFI; 
	unsigned char LangPreferExist;
	unsigned char LangPreferLen;
	unsigned char LangPrefer[8];
	unsigned char ICTIExist;
	unsigned char ICTI;     //发卡方代码表索引
	unsigned char AppLabelExist;
	unsigned char AppLabelLen;
	unsigned char AppLabel[16];
	unsigned char PriorityExist;
	unsigned char Priority; 
	unsigned char PDOLExist;
	unsigned char PDOLLen;
	//unsigned char PDOL[252];
	unsigned char PreferNameExist;
	unsigned char PreferNameLen;
	unsigned char PreferName[16];
	unsigned char IssuerDiscretExist;  //发卡行自定义数据
	unsigned char IssuerDiscretLen;
	//unsigned char IssuerDiscret[254];
	unsigned char LogEntryExist;	
	unsigned char LogEntryLen;
	//unsigned char LogEntry[222];
	unsigned char paypassselectppse61tagexist;
}SELECT_RET;		
//1．2．2 卡读卡记录应答格式
typedef struct {
	unsigned char Type;              //1:DDF,2:ADF
	unsigned char DFNameExist;      //0-non exist;1-exist.
	unsigned char DFNameLen;
	unsigned char DFName[16];       //5-16,ADF or DDF name according to Type.
	unsigned char AppLabelExist;
	unsigned char AppLabelLen;
	unsigned char AppLabel[16];
	unsigned char PreferNameExist;
	unsigned char PreferNameLen;
	unsigned char PreferName[16];
	unsigned char PriorityExist;
	unsigned char Priority;         //tag'87'
	unsigned char DirDiscretExist;
	unsigned char DirDiscretLen;
	//unsigned char DirDiscret[254];
}RECORD_PSE;
//1．2．3 应用标签结构
typedef struct {
    unsigned char tradetypevalue;
	unsigned char ASI;               //0-partial match up to the length;1-match exactly
	unsigned char AIDLen;
	unsigned char AID[16];          //5-16
	#ifdef EMV_LEVEL2TEST
	unsigned char bLocalName;       //If display app list using local language considerless of info in card.0-use card info;1-use local language.
	unsigned char AppLocalNameLen;
	unsigned char AppLocalName[16];
	unsigned char KernelID;
	#endif
}TERMAPP;


typedef struct {
	unsigned char AIDLen;
	unsigned char AID[16];//5-16
	unsigned char AppLabelLen;
	unsigned char AppLabel[16];
	unsigned char PreferNameLen;
	unsigned char PreferName[16];
	unsigned char Priority;
	unsigned char LangPreferLen;
	unsigned char LangPrefer[8];        //2-8
	unsigned char ICTI; //Issuer Code Table Index.lang used for display app list according to ISO8859.but not include Chinese,Korea,etc.
	unsigned char ICTILen;
    unsigned char AidInTermLen;
	unsigned char AidInTerm[16];		//对应的终端的AID和长度 
	unsigned char KernelIdentifierLen;
	unsigned char KernelIdentifier[8];    //Kernel Identifier   jiguang 20121217
	unsigned char ReqKernelID;
    unsigned char tradetypevalue;
}LISTAPPDATA;


//1．2．5  应用标签数据
/*
typedef struct {   
	unsigned char AIDLen;
	unsigned char AID[16];//5-16
	unsigned char AppLabelLen;
	unsigned char AppLabel[16];
	unsigned char PreferNameLen;
	unsigned char PreferName[16];
	unsigned char Priority; //tag'87'
	unsigned char LangPreferLen;
	unsigned char LangPrefer[8];//2-8
	unsigned char ICTI; //Issuer Code Table Index.lang used for display app list according to ISO8859.but not include Chinese,Korea,etc.
	unsigned char ICTILen;   
	unsigned char PDOLLen;
	unsigned char PDOL[127];
	unsigned char DirDiscretLen;
	unsigned char DirDiscret[100];
	unsigned char IssuerDiscretLen;
	unsigned char IssuerDiscret[222];   //  
	unsigned char bLocalName;//If display app list using local language considerless of info in card.0-use card info;1-use local language.
	unsigned char AppLocalNameLen;
	unsigned char AppLocalName[16];
	unsigned char AidInTermLen;
	unsigned char AidInTerm[16];		//对应的终端的AID和长度 
	unsigned char KernelIdentifierLen;
	unsigned char KernelIdentifier[8];    //Kernel Identifier   jiguang 20121217
	unsigned char ReqKernelID;
	
	
	}APPDATA;		//应用数据信息
*/







//
typedef struct{
	unsigned char  Tag[3];//Second byte '00' means only first one byte tag.add third byte to make int variable oven aligned.
	unsigned char  Len1; //Len1>Len2: fix len with Len2;Len1<Len2 and Len2!=255: Len1<= len <=Len2; Len2=255: len=Len1+Len2
	unsigned char  Len2;
	unsigned char  bAmt;//0- non numeric;1-numeric;2-compact numric
	unsigned short address;//var address in struct 
	unsigned char  flagM;//'1'--bit0: mandatory;bit1: SDA mandatory; bit2: DDA mandatory;
	unsigned char  bExist;//0-not presented,1-have been existed.	
}DATAELEMENT;


#define RFD_AID



typedef struct{
	unsigned char  Tag[3];//Second byte '00' means only first one byte tag.add third byte to make int variable oven aligned.
	unsigned char updatecondition;
}PAYPASSTAGBASELIB;



typedef struct
{
/*
	unsigned char AidLen;
	unsigned char Aid[16];
	unsigned char Asi;
*/
    unsigned char tradetypevalue;
	unsigned char AidLen;
	unsigned char Aid[16];//5-16
	unsigned char Asi;  //Application Selection Indicator.0-needn't match exactly(partial match up to the length);1-match exactly
	unsigned char AppVerNum[2];
	unsigned char TacDefault[5]; 
	unsigned char TacOnline[5];
	unsigned char TacDecline[5];
	unsigned char FloorLimit[4];
	unsigned char Threshold[4];
	unsigned char MaxTargetPercent;
	unsigned char TargetPercent;
	unsigned char TermDDOLLen;
	unsigned char TermDDOL[128];
	unsigned char RandTransSel;      //Weather process the Random Transaction Selection(1-process)
    unsigned char VelocityCheck;     //Weather process the Velocity Checking
    unsigned char StatusCheckSupport;
    unsigned char ZeroAmountCheckAllowed;
	unsigned char ReaderCvmRequiredLimit[6];			//Corresponding to the Contactless CVM Limit received from host 
	unsigned char ReaderContactlessTransactionLimit[6];		//Corresponding to the Contactless Transaction Limit received from host 
	unsigned char ReaderContactlessFloorLimit[6];	//Corresponding to the Contactless offline Limit received from host 
    unsigned char bRiskManDataExist;
    unsigned char RiskManData[8];
    unsigned char ZeroAmtAllowOffline;
    #ifndef EMV_LEVEL2TEST
    unsigned char reserved[256];
    
    
    
    #else
    unsigned char bShowRandNum;
	unsigned char bLocalName;//If display app list using local language considerless of info in card.0-use card info;1-use local language.
	unsigned char AppLocalNameLen;
	unsigned char AppLocalName[16];
	unsigned char bForceOnline;
    
	unsigned char terminaltype;              
	unsigned char terminalcapability[3];
	unsigned char terminaladdcapability[5];
    unsigned char appID;				//应用标识
	unsigned char TermTransPredicable[4];	
	unsigned char paywavepredealparam[2];
	unsigned char ondevRTCL[6];
	unsigned char KernelID;
	unsigned char KernelConfigure;
	unsigned char magcvmrequirer;           
	unsigned char magnocvmrequirer;
	unsigned char PaypassMagVer[2];         //paypass magstripe version
    unsigned char ClsAppCap[5];
    unsigned char TermPinCap;					
	unsigned char vlptranslimit[6]; //huxiang add 091013 for Ec and qPBOC
    unsigned char reservedlen;
	unsigned char reserved[128];    //total 485
	#endif
	
}EmvSysIni_STRUCT;









typedef struct 
{
	unsigned char RID[5];
	unsigned char CAPKI;
	#ifdef EMV_LEVEL2TEST
	unsigned char SMCapkFlag;
	#endif
	unsigned char HashInd;
	unsigned char ArithInd;
	unsigned char ModulLen;
	unsigned char Modul[248];
	unsigned char ExponentLen;
	unsigned char Exponent[3];
	unsigned char CheckSumLen;
	unsigned char CheckSum[20];
	unsigned char ExpireDate[4];	//失效期  // 有效期的处理
	#ifdef EMV_LEVEL2TEST
    unsigned char ParamInd;         //公钥参数标识
	unsigned char DGTLSGNTRlen;     //SM flag
	unsigned char DGTLSGNTR[64];
    #else
    unsigned char Reserved[200];
	#endif
}CAPK_STRUCT;

typedef struct{
	unsigned char TACDenial[5];
	unsigned char TACOnline[5];
	unsigned char TACDefault[5];
}ISSUER_TAC;

//从发卡行公钥证书恢复数据的格式
typedef struct{
	unsigned char DataHead;		//'6A'恢复数据头
	unsigned char CertFormat;	    //'02'证书格式
	unsigned char IssuID[4];		//主帐号最左面的3-8个数(右补F)发卡行标识
	unsigned char ExpireDate[2];	//证书失效日期MMYY
	unsigned char CertSerial[3];	//证书序列号
	unsigned char HashInd;		    //哈希算法标识
	unsigned char IPKAlgoInd;	    //发卡行公钥算法标识
	unsigned char IPKLen;		    //发卡行公钥的字节长度
	unsigned char IPKExpLen;		//发卡行公钥指数的字节长度
	unsigned char IPKLeft[212];	//发卡行公钥或公钥最左边的字节NCA-36不够右补BB
	unsigned char HashResult[20]; //哈希结果
	unsigned char DataTrail;		//'BC'恢复数据结尾	
}IPK_RECOVER;

typedef struct{
	unsigned char DataHead;//'6A'
	unsigned char CertFormat;//'04'
	unsigned char AppPAN[10];
	unsigned char ExpireDate[2];
	unsigned char CertSerial[3];
	unsigned char HashInd;
	unsigned char ICCPKAlgoInd;
	unsigned char ICCPKLen;
	unsigned char ICCPKExpLen;	
	unsigned char ICCPKLeft[206];//NI-42
	unsigned char HashResult[20];
	unsigned char DataTrail;//'BC'
}ICCPK_RECOVER;

typedef struct {
	unsigned char DataHead;//'6A'
	unsigned char DataFormat;//'05'
	unsigned char HashInd;//'01'
	unsigned char ICCDynDataLen;
	unsigned char ICCDynData[223];//LDD	<NIC-25
	unsigned char PadPattern[223];//NIC-LDD-25,padded with 'BB'
	unsigned char HashResult[20];		
	unsigned char DataTrail;//'BC'
}SIGN_DYN_APPDATA_RECOVER;

typedef struct {
	unsigned char DataHead;//'6A'
	unsigned char DataFormat;//'03'
	unsigned char HashInd;
	unsigned char DataAuthCode[2];
	unsigned char PadPattern[222];//NI-26
	unsigned char HashResult[20];
	unsigned char DataTrail;//'BC'
}SIGN_STAT_APPDATA_RECOVER;	

typedef struct {
	unsigned char RID[5];
	unsigned char CAPKI;
	unsigned char CERTSerial[3];
}IPK_REVOKE;





typedef struct {
	unsigned char DataHead;//'6A'
	unsigned char CertFormat;//'04'
	unsigned char AppPAN[10];
	unsigned char ExpireDate[2];
	unsigned char CertSerial[3];
	unsigned char HashInd;
	unsigned char ICCPIN_EPKAlgoInd;
	unsigned char ICCPIN_EPKLen;
	unsigned char ICCPIN_EPKExpLen;	
	unsigned char ICCPIN_EPKLeft[206];//NI-42
	unsigned char HashResult[20];
	unsigned char DataTrail;//'BC'
}ICCPIN_EPK_RECOVER;


typedef struct{
	unsigned char IACDenial[5];
	unsigned char IACOnline[5];
	unsigned char IACDefault[5];
}Card_TAC;

typedef struct {
	unsigned char ICCDynNumLen;
	unsigned char ICCDynNum[8];
	unsigned char CryptInfo;
	unsigned char AppCrypt[8];
	unsigned char HashResult[20];
	unsigned char DSSummary2len;
	unsigned char DSSummary2[16];
	unsigned char DSSummary3len;
	unsigned char DSSummary3[16];
	unsigned char TerminalRelayEntropyCDA[4];
	unsigned char DeviceRelayEntropyCDA[4];
	unsigned char MintimeforRelayAPDUCDA[2];
	unsigned char MaxtimeforRelayAPDUCDA[2];
	unsigned char DevEstTransTimeForRelayCDA[2];
	unsigned char DSD_Hash[20];
	
}ICC_DYN_DATA;


typedef struct{
	unsigned char AppPriority[16];
	unsigned char AppSeq[16];
	unsigned char seqtype;
	unsigned char SelectedNum;
	unsigned char SelectedResult;
}DISPSEQLISTDATA;






//paypass Pre-processing struct
typedef struct _PAYPASSPREPROCEFLAG
{
	unsigned char TermCTLEF:1;    //terminal contactless transaction limit exceeded flag
	unsigned char TermCFLEF:1;   //terminal contactless floor limit exceed flag
	unsigned char TermCVMRLEF:1; //terminal CVM required limit exceeded flag
	unsigned char PaywaveCANAI:1;//Contactless Application Not Allowed indicator  jiguang
	unsigned char DRLsupport:1;    //sxl?2022
    unsigned char onlineCrypReq;	// 1: Indicate Online Cryptogram Required (should set TTQ byte 2 bit 8 to 1b later).
	unsigned char cvmReq;			// 1: Indicate CVM Required (should set TTQ byte 2 bit 7 to 1b later).
	unsigned char OndevCTLEF:1;
}PAYPASSPREPROCEFLAG;


typedef struct _DISCRETIONARYITEMITEM
{
	unsigned char errindicationflag;
	unsigned char emvdataflag;
	unsigned char msgdataflag;
}DISCRETIONARYITEMITEM;

typedef struct _OUTPARAMETERSET
{
	unsigned char OutcomeParSet[9];
	unsigned char status;
	unsigned char start;
	unsigned char CVM;
	unsigned char UIRequestOnOutPresent;
	unsigned char UIRequestOnRestartPresent;
	unsigned char DataRecordPresent;
	unsigned char DisDataPresent;
	unsigned char ReceiptinoutParameter;
	unsigned char AIPinoutParameter;
	unsigned char FieldoffinoutParameter;
	unsigned char RemovalTimeoutinoutParameter[2];
	unsigned char OnlineResDatainoutParameter;
	unsigned char opssendflag;
	struct _DISCRETIONARYITEMITEM discretionaryitem;
	unsigned char selectsucdata;
	unsigned short FCIdatalen;
	unsigned char FCIdata[256];
	unsigned char SelectCombDatalen;
	unsigned char SelectCombData[20];
}OUTPARAMETERSET;



#define USERINTERFACEREQDATASIZE  22
typedef struct _USERINTERFACEREQDATA
{
	unsigned char MessageID;
	unsigned char Status;
	unsigned char HoldTime[3];
	unsigned char LanguagePreference[8];
	unsigned char ValueQualifier;
	unsigned char value[6];
	unsigned char CurrencyCode[2];
	unsigned char LanguagePreferenceLen;
	unsigned char sendMsgFlag;
}USERINTERFACEREQDATA;


typedef struct _ERRORID   //DF8115 - 6
{
	unsigned char L1;
	unsigned char L2;
	unsigned char L3;
	unsigned char SW12[2];
	unsigned char MsgOnError;
}ERRORID;



#define MAXPHONEMESSAGETABLENUM 5
typedef struct
{
	unsigned char PCIIMASK[3];
	unsigned char PCIIVALUE[3];
	unsigned char MESSAGE;
	unsigned char STATUS;
}PHONEMESSAGETABLE;



typedef struct
{
    unsigned int phonemessagetablenum;
	PHONEMESSAGETABLE phonemessagetable[MAXPHONEMESSAGETABLENUM];
}PHONEMESSAGETABLEINFO;



typedef struct
{
	unsigned char tag[4];
	unsigned char updatecondition;
	unsigned short tagdatalen;
	unsigned short tagdatapos;
	
}PAYPASS_DEFTAGDATA;



#define PAYPASSTAGINFOFILE       "paypasstag"
#define PAYPASSTAGDATAFILE       "paypasstad"


#define MAXPAYPASSDEFTAGNUM 50   
#define PAYPASS_DEFTAGINFOLEN 1024
#define PAYPASS_TERMTAGDATABAKLEN 1024
typedef struct
{
    unsigned int PaypassDefTagNum;
	unsigned int tagdatalen;
	PAYPASS_DEFTAGDATA PaypssDefTagData[MAXPAYPASSDEFTAGNUM];
}PAYPASS_DEFTAG;  //30 TERMINFO tag 个对于密码键盘来说是够的，所有的TERMINFO不会超过1K





//TermDataBase
//#define PAYPASSTERMICCTAGEXISTFILE  "ticctagflag"
#define PAYPASS_TAGBASEFILELEN 1024


#define PAYPASS_UPDATECONDITION_ACT  0x10
#define PAYPASS_UPDATECONDITION_RA   0x20
#define PAYPASS_UPDATECONDITION_K    0x40
#define PAYPASS_KNOWNTAG             0x80



#define PAYPASS_DETAG                0x04
#define PAYPASS_TAGVALUEEMPTY        0x08




typedef unsigned char (*core_checkifcardintornlog)(void);
typedef unsigned char (*core_RECOVERAC)(APDU_SEND *apdu_s);
typedef unsigned char (*core_deletetornlog)(void);
typedef void (*core_addtornlog)(uintptr_t AppUnionStructaddr);
typedef void (*core_senduserinterfacerequestdata)(unsigned int step);
typedef void (*core_sendoutparamset)(unsigned int step);
typedef void (*core_sendDisData)(void);
typedef void (*core_sendendapplicationdatarecord)(void);
typedef unsigned char (*core_GetTagUpdateCondition)(unsigned char *tag,unsigned char taglen);
typedef unsigned char (*core_copytornrecorddata)(void);
typedef unsigned char (*core_freetornlogtempdata)(int retCode);
typedef void (*core_promptremovecardsoundled)(void);
typedef void (*core_retrivesavedtornrecord)(void);
typedef void (*core_sendout)(OUTPARAMETERSET *outparameterset, USERINTERFACEREQDATA *userinterfacereqdata);
typedef void (*core_discoversendoutparamonetime)(unsigned int step);
typedef void (*core_discoveroperatorspecprocess_beforegpo)(uintptr_t AppUnionStructaddr);
typedef void (*core_discoveroperatorspecextendlog)(uintptr_t AppUnionStructaddr);
typedef void (*core_discoveroperatorspecpostcomplete)(uintptr_t AppUnionStructaddr);
typedef unsigned char (*core_checkifcardinblacklist)(unsigned char withpanseq);
typedef void (*core_expressapplyDRL)(uintptr_t AppUnionStructaddr); 



//将需要认证的数据放到最前面，加快读取速度
//paypass recovery data
#define TORNRECORDFLAG   "\x55\xaa\x66\xbb"
typedef struct _TornTransactionLogRecordSIZE{
         unsigned char flag[4];          //\x55\xaa\x55\xaa说明有记录
        unsigned char recordseqnum[6];
		unsigned char transdatetime[7];
		unsigned char AmtAuthNum[6];    //tag'9F02' Authorised amount of BCD numeric
        unsigned char AmtOtherNumexist;
		unsigned char AmtOtherNum[6];         //tag'9F03' Other(cashback) amount of BCD numeric
		unsigned char PANLen;
		unsigned char PAN[10];
		unsigned char PANSeqexist;
		unsigned char PANSeq;					//identify card with same pan.
		unsigned char PayPassPreBalanceExist;   //
		unsigned char PayPassPreBalance[6];     //paypass tag '9f50'  jiguang 20121220 add
		unsigned char CDOL1RelatedLen; 
		unsigned char CDOL1RelatedData[256];  //最大长度暂定这么多
		unsigned char CVMResult[3];			//tag'9F34' cardholder verification methods perform result
		unsigned char DRDOLRelatedLen; 
		unsigned char DRDOLRelatedData[256];  //最大长度暂定这么多
		unsigned char DSSummary1Len;    //8  or 16
		unsigned char DSSummary1[16];
		unsigned char IDSStatus;
		unsigned char InterfaceDeviceSerialNumberExist;
		unsigned char InterfaceDeviceSerialNumber[8];
		unsigned char PDOLRelatedLen;
		unsigned char PDOLRelatedData[256];
		unsigned char ReferenceControlParameter;
		unsigned char TermCapab[3];			  //tag'9F33' terminal capability
		unsigned char CountryCodeexist;
		unsigned char CountryCode[2];		  //tag'9F1A' Terminal country code BCD
		unsigned char TermType;				  //tag'9F35' Terminal type
		unsigned char TVR[5];				  //tag'95'   Terminal Verification Results
        unsigned char TransCateCodeexist;
		unsigned char TransCateCode;          //tag '9F53' Transaction Category Code, Mastercard M/Chip private data.
        unsigned char TransCurcyCodeexist;
		unsigned char TransCurcyCode[2];      //tag'5F2A'
		unsigned char TransDate[3];           //tag'9A'   YYMMDD
		unsigned char TransTime[3];           //tag'9F21',HHMMSS,BCD
		unsigned char TransTypeValue;         //tag'9C',
		unsigned char UnpredictNum[4];        //tag'9F37' Terminal created for each transaction.
		unsigned char CDOL1Len;
		unsigned char CDOL1[256];
}ATTRIBUTE TornTransactionLogRecordSize;

typedef struct _TornTransactionLogRecord{
        unsigned char flag[4];          //\x55\xaa\x55\xaa说明有记录
        unsigned char recordseqnum[6];
		unsigned char transdatetime[7];
		unsigned char AmtAuthNum[6];    //tag'9F02' Authorised amount of BCD numeric
        unsigned char AmtOtherNumexist;
		unsigned char AmtOtherNum[6];         //tag'9F03' Other(cashback) amount of BCD numeric
		unsigned char PANLen;
		unsigned char PAN[10];
		unsigned char PANSeqexist;
		unsigned char PANSeq;					//identify card with same pan.
		unsigned char PayPassPreBalanceExist;   //
		unsigned char PayPassPreBalance[6];     //paypass tag '9f50'  jiguang 20121220 add
		unsigned char CDOL1RelatedLen; 
		unsigned char CDOL1RelatedData[256];  //最大长度暂定这么多
		unsigned char CVMResult[3];			//tag'9F34' cardholder verification methods perform result
		unsigned char DRDOLRelatedLen; 
		unsigned char DRDOLRelatedData[256];  //最大长度暂定这么多
		unsigned char DSSummary1Len;    //8  or 16
		unsigned char DSSummary1[16];
		unsigned char IDSStatus;
		unsigned char InterfaceDeviceSerialNumberExist;
		unsigned char InterfaceDeviceSerialNumber[8];
		unsigned char PDOLRelatedLen;
		unsigned char PDOLRelatedData[256];
		unsigned char ReferenceControlParameter;
		unsigned char TermCapab[3];			  //tag'9F33' terminal capability
		unsigned char CountryCodeexist;
		unsigned char CountryCode[2];		  //tag'9F1A' Terminal country code BCD
		unsigned char TermType;				  //tag'9F35' Terminal type
		unsigned char TVR[5];				  //tag'95'   Terminal Verification Results
        unsigned char TransCateCodeexist;
		unsigned char TransCateCode;          //tag '9F53' Transaction Category Code, Mastercard M/Chip private data.
        unsigned char TransCurcyCodeexist;
		unsigned char TransCurcyCode[2];      //tag'5F2A'
		unsigned char TransDate[3];           //tag'9A'   YYMMDD
		unsigned char TransTime[3];           //tag'9F21',HHMMSS,BCD
		unsigned char TransTypeValue;         //tag'9C',
		unsigned char UnpredictNum[4];        //tag'9F37' Terminal created for each transaction.
        // add 20170314
        unsigned char TerminalRelayEntropyexist;
        unsigned char TerminalRelayEntropy[4];  //DF8301
        unsigned char DeviceRelayEntropyexist;
		unsigned char DeviceRelayEntropy[4];    //DF8302
		unsigned char MinTimeForRelayexist;
		unsigned char MinTimeForRelay[2];       //DF8303
		unsigned char MaxTimeForRelayexist;
		unsigned char MaxTimeForRelay[2];       //DF8304
		unsigned char DEVEstimatedTimeForRelayexist;
		unsigned char DEVEstimatedTimeForRelay[2]; //DF8305
		unsigned char MeasuredRelayProcessTimeexist;
		unsigned char MeasuredRelayProcessTime[2]; //DF8306
		unsigned char RRPCounterexist;
		unsigned char RRPCounter;                    //DF8307
		unsigned char CDOL1Len;
		unsigned char CDOL1[256];
		unsigned char Reserved[2048 - sizeof(TornTransactionLogRecordSize) - 2];
		unsigned char crc[2];
}ATTRIBUTE TornTransactionLogRecord;




typedef struct
{
	unsigned int index;
	unsigned int exit;
	unsigned char PANLen;
	unsigned char PAN[10];
	unsigned char PANseqexist;
	unsigned char PANseq;
	unsigned char recordseqnum[6];
	unsigned char transdatetime[7];
}TORNTRANSACTIONMAP;



typedef struct _TORNTRANSACTIONMAPLIST
{
	TORNTRANSACTIONMAP TornTransactionInfo;
	struct _TORNTRANSACTIONMAPLIST *next;
}TORNTRANSACTIONMAPLIST;


typedef struct
{
	unsigned char *flashusedflag;
	unsigned int  TornMaxNum;
	unsigned int currentusedindex;
	TORNTRANSACTIONMAPLIST *tornhead;
}TORNTRANSACTIONMAPTOTALINFO;



#define DISCOVERTEARINGLOGFLAG   "\x55\xaa\x77\xbb"
typedef struct _DiscoverTearingLogSize{
    
    
    unsigned char flag[4];          //\x55\xaa\x55\xaa说明有记录
    unsigned char AidLen;
    unsigned char Aid[16];
    unsigned char CardFeatureDescLen;
    unsigned char CardFeatureDesc[252];
    unsigned char CardFeatureVer;
    unsigned char PDOLDataLen;
	unsigned char PDOLData[255];
    unsigned char APDUP1;
    
    
}DiscoverTearingLogSize;

typedef struct _DiscoverTearingLog{
        
        unsigned char flag[4];          //\x55\xaa\x55\xaa说明有记录
        unsigned char AidLen;
        unsigned char Aid[16];
        unsigned char CardFeatureDescLen;
        unsigned char CardFeatureDesc[252];
        unsigned char CardFeatureVer;
        unsigned char PDOLDataLen;
		unsigned char PDOLData[255];
        unsigned char APDUP1;
		unsigned char Reserved[2048 - sizeof(DiscoverTearingLogSize) - 2];
		unsigned char crc[2];
}ATTRIBUTE DiscoverTearingLog;






//=电子现金 NowTask ectrade huxiang add for EC-------
#define EMV_EC_CASH				0x2000      					//现金充值
#define EMV_EC_QCACC			 	0x2001      					//指定账户圈存
#define EMV_EC_QCACCNO			0x2002      					//非指定账户圈存
#define EMV_READLOG      		0x2003      					//读日志
#define PAYWAVE_CASH            0x2004
/*******************************************************
定义的变量      2008-03-31 
修改信息:

********************************************************/


 

/*******************************************************
基本函数        2008-03-31 
修改信息:
********************************************************/
//2.1.1 解析TAG数据的长度



/*******************************************************
应用选择函数        2008-03-31 
修改信息:
********************************************************/



extern unsigned char Paypass_TornRecordRead(unsigned int index,TornTransactionLogRecord *torntransactionlogrecord);
extern unsigned char Paypass_TornRecordSave(unsigned int index,TornTransactionLogRecord *torntransactionlogrecord);
extern int Paypass_getspectagdata(unsigned char *tag,unsigned char taglen,unsigned char *tagdata,unsigned short *tagdatalen,unsigned char *updatecondition);
extern int Paypass_CheckSpecTag(unsigned char *tag,unsigned char taglen,unsigned short *tagdatalen);

extern unsigned char Paypass_copytornrecorddata(void);
extern unsigned char Paypass_FreeTornLogTempData(void);
extern unsigned char Emv_CheckDateFormat(unsigned char * date);




#define PAYPASSSTEP_S51_11_0    51110
#define PAYPASSSTEP_S51_12_0    51120
#define PAYPASSSTEP_S52_5       5205
#define PAYPASSSTEP_S52_7       5207
#define PAYPASSSTEP_S52_8       5208
#define PAYPASSSTEP_S52_9       5209
#define PAYPASSSTEP_S52_11      5211
#define PAYPASSSTEP_S52_13      5213
#define PAYPASSSTEP_S52_14      5214
#define PAYPASSSTEP_S52_18      5218
#define PAYPASSSTEP_S52_19      5219
#define PAYPASSSTEP_S53_5       5305
#define PAYPASSSTEP_S53_7       5307
#define PAYPASSSTEP_S53_8       5308
#define PAYPASSSTEP_S53_13      5313
#define PAYPASSSTEP_S53_14      5314
#define PAYPASSSTEP_S53_15      5315
#define PAYPASSSTEP_S1_7_0      1070
#define PAYPASSSTEP_S1_7_1      1071
#define PAYPASSSTEP_S1_8_0      1080
#define PAYPASSSTEP_S1_22_0     1220
#define PAYPASSSTEP_S2_3_0      2030
#define PAYPASSSTEP_S2_4_0      2040
#define PAYPASSSTEP_S3_4_0      3040
#define PAYPASSSTEP_S3_5_0      3050
#define PAYPASSSTEP_S3_9_1      3091
#define PAYPASSSTEP_S3_9_2      3092
#define PAYPASSSTEP_S3_12_0     3120
#define PAYPASSSTEP_S3_14_0     3140
#define PAYPASSSTEP_S3_18       3180
#define PAYPASSSTEP_S3_78       3780
#define PAYPASSSTEP_S3_90_1     3901
#define PAYPASSSTEP_S3_90_2     3902

#define PAYPASSSTEP_SR1_5_1     11051
#define PAYPASSSTEP_SR1_5_2     11052
#define PAYPASSSTEP_SR1_12      11120
#define PAYPASSSTEP_SR1_13      11130
#define PAYPASSSTEP_SR1_16      11160
#define PAYPASSSTEP_SR1_17      11170
#define PAYPASSSTEP_SR1_20      11200
#define PAYPASSSTEP_SR1_21      11210

#define PAYPASSSTEP_S3_E41_0  103400
#define PAYPASSSTEP_S4_E4_0   104040
#define PAYPASSSTEP_S4_E5_0   104050
#define PAYPASSSTEP_S4_E6_0   104060
#define PAYPASSSTEP_S4_E10_1  104101
#define PAYPASSSTEP_S4_E10_2  104102
#define PAYPASSSTEP_S4_E13_0  104130
#define PAYPASSSTEP_S4_E15_0  104152
#define PAYPASSSTEP_S4_E27_1  104271
#define PAYPASSSTEP_S4_E27_2  104272
#define PAYPASSSTEP_S5_5        50500
#define PAYPASSSTEP_S5_6        50600
#define PAYPASSSTEP_S5_E17_1  105171
#define PAYPASSSTEP_S5_E17_2  105172
#define PAYPASSSTEP_S5_E27_1  105271
#define PAYPASSSTEP_S5_E27_2  105272
#define PAYPASSSTEP_S5_E31_0  105310
#define PAYPASSSTEP_S6          6000
#define PAYPASSSTEP_S6_10       6100
//#define PAYPASSSTEP_S6_20_1     6201
//#define PAYPASSSTEP_S6_20_2     6202
#define PAYPASSSTEP_S456_23     6230
#define PAYPASSSTEP_S7_8        7080

#define PAYPASSSTEP_S16_E1_0  116010
#define PAYPASSSTEP_S16_E2_0  116020
#define PAYPASSSTEP_S16_E3_0  116030
#define PAYPASSSTEP_CVM_E4_0  600040
#define PAYPASSSTEP_CVM_E8_0  600080

#define PAYPASSSTEP_CVM_E18_0 600180
#define PAYPASSSTEP_CVM_E18_1 600181
#define PAYPASSSTEP_GAC_6     700600
#define PAYPASSSTEP_GAC_11    701100
#define PAYPASSSTEP_GAC_12    701200
#define PAYPASSSTEP_GAC_13    701300
#define PAYPASSSTEP_S78_20_0   78200
#define PAYPASSSTEP_S13_4_0    13040
#define PAYPASSSTEP_S13_5_0    13050
#define PAYPASSSTEP_S13_10_0   13100
#define PAYPASSSTEP_S13_13_0   13130
#define PAYPASSSTEP_S13_12_1   13121
#define PAYPASSSTEP_S13_14_4   13144
#define PAYPASSSTEP_S13_42_0   13420
#define PAYPASSSTEP_S13_44_0   13440
#define PAYPASSSTEP_S13_43_0   13430
#define PAYPASSSTEP_S13_45_0   13450
#define PAYPASSSTEP_S13_32_0   13320
#define PAYPASSSTEP_S13_33_0   13330
#define PAYPASSSTEP_S13_23_0   13230
#define PAYPASSSTEP_S13_25_0   13250
#define PAYPASSSTEP_S13_26_0   13260
#define PAYPASSSTEP_S14_21_1   14211
#define PAYPASSSTEP_S14_33_0   14330
#define PAYPASSSTEP_S14_34_0   14340
#define PAYPASSSTEP_S16_E7     11670
#define PAYPASSSTEP_S10_E5_0  110050
#define PAYPASSSTEP_S10_E6_0  110060
#define PAYPASSSTEP_S10_11    110110
#define PAYPASSSTEP_S10_E14_0 110140
#define PAYPASSSTEP_S10_E16_0 110160
#define PAYPASSSTEP_S10_E18_0 110180
#define PAYPASSSTEP_S10_E50_0 110500
#define PAYPASSSTEP_S10_E52_0 110520
#define PAYPASSSTEP_S10_E53_0 110530
#define PAYPASSSTEP_S9_7      109070
#define PAYPASSSTEP_S9_8      109080
#define PAYPASSSTEP_S9_E9_0   109090
#define PAYPASSSTEP_S9_E10_0  109100
#define PAYPASSSTEP_S9_E14_0  109140
#define PAYPASSSTEP_S9_E15_0  109150
#define PAYPASSSTEP_S9_E17_0  109170
#define PAYPASSSTEP_S10_E19_0 110190
#define PAYPASSSTEP_S10_E20_0 110200
#define PAYPASSSTEP_S10_E22_0 110220
#define PAYPASSSTEP_S10_E24_0 110240
#define PAYPASSSTEP_S9_E27_0  109270
#define PAYPASSSTEP_S11_E46_0 111460
#define PAYPASSSTEP_S11_E90_0 111900
#define PAYPASSSTEP_S11_E95_0 111950
#define PAYPASSSTEP_S11_101    1111010
#define PAYPASSSTEP_S11_E110_0 1111100
#define PAYPASSSTEP_S11_E112_0 1111120
#define PAYPASSSTEP_S11_E113_0 1111130
#define PAYPASSSTEP_S11_E114_1 1111141
#define PAYPASSSTEP_S11_E114_2 1111142
#define PAYPASSSTEP_S11_E114_3 1111143
#define PAYPASSSTEP_S11_E114_4 1111144
#define PAYPASSSTEP_S11_E114_5 1111145
#define PAYPASSSTEP_S11_E115_1 1111151
#define PAYPASSSTEP_S11_E115_2 1111152
#define PAYPASSSTEP_S11_E115_3 1111153
#define PAYPASSSTEP_S11_E115_4 1111154
#define PAYPASSSTEP_S11_E115_5 1111155
#define PAYPASSSTEP_S11_E115_6 1111156
#define PAYPASSSTEP_S11_E115_7 1111157
#define PAYPASSSTEP_S11_E115_8 1111158
#define PAYPASSSTEP_S11_E115_9 1111159
#define PAYPASSSTEP_S11_E119_0 1111190
#define PAYPASSSTEP_S11_E120_1 1111201
#define PAYPASSSTEP_S11_E120_2 1111202
#define PAYPASSSTEP_S12_5      12050
#define PAYPASSSTEP_S12_6      12060
#define PAYPASSSTEP_S15_12     15120
#define PAYPASSSTEP_S15_10     15100

#define PAYPASS_SAVEREQDATA_LANGPREFERENCE 1



#define BLACKLISTSM3_ENABLE_BLACKLISTENABLE  1


#define EXPRESSSTEP_FLOW_COMPLETE  101
#define EXPRESSSTEP_TRYANOTHERINTERFACE    102
#define EXPRESSSTEP_ENDAPPLICATION  103
#define EXPRESSSTEP_OTHERCARD       104
#define EXPRESSSTEP_TRYAGAIN        105
#define EXPRESSSTEP_SELECTNEXT      106
#define EXPRESSSTEP_REQANOTHERPAYMENT 107


#define EXPRESSSTEP_TABLE_8_2      8002
#define EXPRESSSTEP_TABLE_11_1     11001
#define EXPRESSSTEP_TABLE_11_2     11002
#define EXPRESSSTEP_TABLE_11_3     11003
#define EXPRESSSTEP_TABLE_11_4     11004
#define EXPRESSSTEP_TABLE_11_2_1   11201

#define EXPRESSSTEP_FLOW_8_2_4_1   80020401
#define EXPRESSSTEP_FLOW_8_2_5     80020500
#define EXPRESSSTEP_FLOW_TC_11_2_4 110020400



#define DISCOVERSTEP_B7             7
#define DISCOVERSTEP_B8             8
#define DISCOVERSTEP_B9             9
#define DISCOVERSTEP_B11            11
#define DISCOVERSTEP_B12            12


#define DISCOVERSTEP_COMPLETE       3011
#define DISCOVERSTEP_ONLINERESTART  5001
#define DISCOVERSTEP_ONLINEENDAPPLICATION 6001




#define PURESTEP_ENDAPPLICATION   




#define PURESTEP_REQANOTHERPAYMENT   703
#define PURESTEP_TRYAGAIN            705
#define PURESTEP_CARDREADOK          706
#define PURESTEP_TRYANOTHERINTERFACE 707
#define PURESTEP_CANCEL              708

#define PURESTEP_FLOW_COMPLETE       710
#define PURESTEP_FLOW_COMPLETEONERR  711
#define PURESTEP_FLOW_SELECTNEXT     712
#define PURESTEP_ONLINERESTART       713
#define PURESTEP_ERRREACTIVATION     714
#define PURESTEP_AUTHENYOURDEVICE    715
#define PURESTEP_COMMUERR            716


#define PURESTEP_R5_3_1   050301
#define PURESTEP_R5_3_2   050302
#define PURESTEP_R5_5_0   050500
#define PURESTEP_R5_6_0   050600



#define MIRSTEP_FLOW_COMPLETE       301
#define MIRSTEP_TRYANOTHERINTERFACE    302
#define MIRSTEP_ENDAPPLICATION  303
#define MIRSTEP_OTHERCARD       304
#define MIRSTEP_TRYAGAIN        305
#define MIRSTEP_SELECTNEXT      306
#define MIRSTEP_REQANOTHERPAYMENT 307
#define MIRSTEP_CIDERR            308
#define MIRSTEP_TWOPRESENTATIONS  309


#endif


