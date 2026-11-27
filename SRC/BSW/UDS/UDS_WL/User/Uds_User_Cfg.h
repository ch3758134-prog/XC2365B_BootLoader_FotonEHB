


#define	UDS_APPL_DL_MAX		1200U	/*UDS TP层Buf长度*/

#define	UDS_P2_SERVER_MAX	50U		/*P2Server最大50ms，1ms分辨率*/
#define	UDS_P2EX_SERVER_MAX	500U		/*P2*Server最大5000ms，10ms分辨率*/

#define	UDS_TASK_CYCLE_TIME	8U		/*TASK周期时间0.125ms*/
#define	UDS_S3_SERVER_MAX	5000U * UDS_TASK_CYCLE_TIME	/*S3Server最大500个TASK周期*/


/***************************************************************************************/
/*UDS 读DID数据定义*/
extern const uint8	ui8_Boot_Version[4U];

//APP有效区域PAGE内容
#define Appl_Valid_Buff_LEN 0x80
extern uint8 ui8_Appl_Valid_Flag_Buff[Appl_Valid_Buff_LEN];

//安全算法随机SEED
extern uint32	ui32_Seed_Value;

