
/***************************************************************************************/
/*UDS SID服务个数定义*/
#define	UDS_SID_NUMBER			12U			/*SID个数*/

/***************************************************************************************/
/*UDS地址类型定义*/
#define	UDS_ADDR_TYPE_PHY		0x01U		/*物理地址类型*/
#define	UDS_ADDR_TYPE_FUNC		0x02U		/*功能地址类型*/

/***************************************************************************************/
/*UDS服务定义*/
#define	UDS_TASK_IDLE			0U			/*UDS任务空闲*/
#define	UDS_TASK_SID_DSC		1U			/*DiagnosticSessionControl任务*/
#define	UDS_TASK_SID_ER			2U			/*ECUReset任务*/
#define	UDS_TASK_SID_SA			3U			/*SecurityAccess任务*/
#define	UDS_TASK_SID_CC			4U			/*CommunicationControl任务*/
#define	UDS_TASK_SID_TP			5U			/*TesterPresent任务*/
#define	UDS_TASK_SID_RDBI		6U			/*ReadDataByIdentifier任务*/
#define	UDS_TASK_SID_WDBI		7U			/*WriteDataByIdentifier任务*/
#define	UDS_TASK_SID_RD			8U			/*RequestDownload任务*/
#define	UDS_TASK_SID_TD			9U			/*TransferData任务*/
#define	UDS_TASK_SID_RTE		10U			/*RequestTransferExit任务*/
#define	UDS_TASK_SID_RC		    11U			/*RoutineControl任务*/
#define	UDS_TASK_SID_CDS		12U			/*ControlDTCSetting任务*/


/***************************************************************************************/
/*UDS responseCode定义*/
#define	UDS_RES_CODE_PR			0x00U		/*positiveResponse*/
#define	UDS_RES_CODE_GR			0x10U		/*generalReject*/
#define	UDS_RES_CODE_SNS		0x11U		/*serviceNotSupported*/
#define	UDS_RES_CODE_SFNS		0x12U		/*subFunctionNotSupported*/
#define	UDS_RES_CODE_IMLOIF		0x13U		/*incorrectMessageLengthOrInvalidFormat*/
#define	UDS_RES_CODE_RTL		0x14U		/*responseTooLong*/
#define	UDS_RES_CODE_BRR		0x21U		/*busyRepeatRequest*/
#define	UDS_RES_CODE_CNC		0x22U		/*conditionsNotCorrect*/
#define	UDS_RES_CODE_RSE		0x24U		/*requestSequenceError*/
#define	UDS_RES_CODE_NRFSC		0x25U		/*noResponseFromSubnetComponent*/
#define	UDS_RES_CODE_FPEORA		0x26U		/*failurePreventsExecutionOfRequestedAction*/
#define	UDS_RES_CODE_ROOR		0x31U		/*requestOutOfRange*/
#define	UDS_RES_CODE_SAD		0x33U		/*securityAccessDenied*/
#define	UDS_RES_CODE_IK			0x35U		/*invalidKey*/
#define	UDS_RES_CODE_ENOA		0x36U		/*exceedNumberOfAttempts*/
#define	UDS_RES_CODE_RTDNE		0x37U		/*requiredTimeDelayNotExpired*/
#define	UDS_RES_CODE_UDNA		0x70U		/*uploadDownloadNotAccepted*/
#define	UDS_RES_CODE_TDS		0x71U		/*transferDataSuspended*/
#define	UDS_RES_CODE_GPF		0x72U		/*generalProgrammingFailure*/
#define	UDS_RES_CODE_WBSC		0x73U		/*wrongBlockSequenceCounter*/
#define	UDS_RES_CODE_RCRRP		0x78U		/*requestCorrectlyReceived-ResponsePending*/
#define	UDS_RES_CODE_SFNSIAS	0x7EU		/*subFunctionNotSupportedInActiveSession*/
#define	UDS_RES_CODE_SNSIAS		0x7FU		/*serviceNotSupportedInActiveSession*/
#define	UDS_RES_CODE_RPMTH		0x81U		/*rpmTooHigh*/
#define	UDS_RES_CODE_RPMTL		0x82U		/*rpmTooLow*/
#define	UDS_RES_CODE_EIR		0x83U		/*engineIsRunning*/
#define	UDS_RES_CODE_EINR		0x84U		/*engineIsNotRunning*/
#define	UDS_RES_CODE_ERTTL		0x85U		/*engineRunTimeTooLow*/
#define	UDS_RES_CODE_TEMPTH		0x86U		/*temperatureTooHigh*/
#define	UDS_RES_CODE_TEMPTL		0x87U		/*temperatureTooLow*/
#define	UDS_RES_CODE_VSTH		0x88U		/*vehicleSpeedTooHigh*/
#define	UDS_RES_CODE_VSTL		0x89U		/*vehicleSpeedTooLow*/
#define	UDS_RES_CODE_TPTH		0x8AU		/*throttle/PedalTooHigh*/
#define	UDS_RES_CODE_TPTL		0x8BU		/*throttle/PedalTooLow*/
#define	UDS_RES_CODE_TRNIN		0x8CU		/*transmissionRangeNotInNeutral*/
#define	UDS_RES_CODE_TRNIG		0x8DU		/*transmissionRangeNotInGear*/
#define	UDS_RES_CODE_BSNC		0x8FU		/*brakeSwitch(es)NotClosed (brake pedal not pressed or not applied)*/
#define	UDS_RES_CODE_SLNIP		0x90U		/*shifterLeverNotInPark*/
#define	UDS_RES_CODE_TCCL		0x91U		/*torqueConverterClutchLocked*/
#define	UDS_RES_CODE_VTH		0x92U		/*voltageTooHigh*/
#define	UDS_RES_CODE_VTL		0x93U		/*voltageTooLow*/
#define	UDS_RES_CODE_INVALID	0xFFU		/*无效*/

typedef	struct
{
	boolean	b_Service_Enable;		/*UDS服务使能标志，TRUE使能，FALSE禁止*/
	uint16	ui16_S3_Timer;			/*S3Server计数器*/
	uint8	ui8_Cur_Task;			/*当前任务*/
}Struct_Uds_Dcm_Info;				/*UDS Dcm信息*/

typedef	struct
{
	uint8	*ui8_pTA_Type;			/*目标地址类型*/
	uint8	ui8_SID;				/*SID*/
	uint8	*ui8_pMsgData;			/*消息指针*/
	uint16	*ui16_pLength;			/*消息长度*/
	uint8	*ui8_pResult;			/*结果*/
}Struct_Uds_Indication;				/*UDS Indication信息*/

typedef	struct
{
	uint8	ui8_ResCode;			/*响应码*/
	boolean	b_SuppressPosRspBit;	/*抑制肯定响应位*/
	uint8	*ui8_pMsgData;			/*消息指针*/
	uint16	*ui16_pLength;			/*消息长度*/
}Struct_Uds_Response;				/*UDS Response信息*/

typedef	struct
{
	uint8	ui8_SID;			/*服务ID*/
	uint8	ui8_Addr_Support;	/*支持的地址类型*/
								/*物理地址 Bit0—— 1:支持  0:不支持*/
								/*功能地址 Bit1—— 1:支持  0:不支持*/
	uint8	ui8_Session_Support;/*支持的session*/
								/*Default 		Bit0—— 1:支持  0:不支持*/
								/*Programming 	Bit1—— 1:支持  0:不支持*/
								/*Extended 		Bit2—— 1:支持  0:不支持*/
	boolean	b_Security_En;		/*是否需要解密钥	TRUE:需要,	FALSE:不需要*/
	uint16	ui16_DL_Min;		/*消息最小长度*/
	uint16	ui16_DL_Max;		/*消息最大长度*/
	void	(*pFunc)(uint8*, uint16);	/*服务函数*/
}Struct_Uds_Cfg_Info;			/*诊断服务配置信息*/

extern	Struct_Uds_Dcm_Info		st_Uds_Dcm_Info;	/*UDS Dcm信息*/
extern	Struct_Uds_Indication	st_Uds_Indication;	/*UDS Indication信息*/
extern	Struct_Uds_Response		st_Uds_Response;	/*UDS Response信息*/
extern	uint8  AppProgCondtion;
