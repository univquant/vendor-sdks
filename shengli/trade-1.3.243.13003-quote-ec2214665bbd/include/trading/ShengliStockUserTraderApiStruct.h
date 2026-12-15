/*!
* \file  ShengliStockUserTraderApiStruct.h
* \brief 查询客户端公共的头文件
*
* 此文件描述了交易客户端结构体的定义
*
* \author  SHENGLI
* \version 1.0
* \date    2014-04-18
*/

#ifndef SECURITY_STOCKTRADERSTRUCT_H
#define SECURITY_STOCKTRADERSTRUCT_H

#if _MSC_VER > 1000
#pragma once
#endif 

#include "ShengliStockUserApiDataType.h"

#pragma pack(push, 1)

///协议版本号校验
struct CShengliStockProtoVersionCheckField
{
	///客户端协议版本号
	TShengliStockProtoVersionType ProtoVersion;
};

//地址配置
struct CShengliStockAddrConfigField
{
	///TCP交易地址
	TShengliStockIP 	TcpTradeIP;
	///Tcp交易端口
	TShegliStockPort	TcpTradePort;
	///Udp交易端口
	TShegliStockPort	UdpTradePort;
	///TCP查询地址
	TShengliStockIP 	TcpQueryIP;
	///Tcp查询端口
	TShegliStockPort	TcpQueryPort;
	///Udp本地地址
	TShengliStockIP 	UdpLocalIP;
	///Udp本地端口
	TShegliStockPort	UdpLocalPort;
	CShengliStockAddrConfigField()
    {
        TcpTradeIP[0] = 0x00;
        TcpTradePort  = 0;
        UdpTradePort  = 0;
        TcpQueryIP[0] = 0x00;
        TcpQueryPort  = 0;
        TcpQueryIP[0] = 0x00;
        UdpLocalPort  = 0;
    }

	std::string ToString()
	{
		std::stringstream str ;

		str << "TcpTradeIP:" <<  TcpTradeIP 
			<< " TcpTradePort:" 	<<  TcpTradePort 
			<< " UdpTradePort:" 	<<  UdpTradePort  
			<< " TcpQueryIP:" 	<<  TcpQueryIP  
			<< " TcpQueryPort:" 	<<  TcpQueryPort 
			<< " UdpLocalIP:" 	<<  UdpLocalIP 
			<< " UdpLocalPort:" 	<<  UdpLocalPort ; 

		return str.str();
	}

};


//连接配置
struct CShengliStockConnConfigField
{
	///交易接收绑核（填写小于0的数为不绑核-1,默认不绑核）
	TShengliStockBindCpuNumType			TradeRecvNum;
	///交易处理绑核（填写小于0的数为不绑核-1，默认不绑核）
	TShengliStockBindCpuNumType			TradeProcNum;
	///查询接收绑核（填写小于0的数为不绑核-1，默认不绑核）
	TShengliStockBindCpuNumType			QueryRecvNum;
	///查询处理绑核（填写小于0的数为不绑核-1，默认不绑核）
	TShengliStockBindCpuNumType			QueryProcNum;
	///交易处理模式（同步为SOCKET_THREAD_SYNC，异步为SOCKET_THREAD_ASYNC，默认为同步）
	TShengliStockSyncMethodType			TradeSyncMethod;
	///查询处理模式（同步为SOCKET_THREAD_SYNC，异步为SOCKET_THREAD_ASYNC，默认为同步）
	TShengliStockSyncMethodType			QuerySyncMethod;
	///交易接收睡眠时间（填写时间大于等于0，单位为us，默认为0）
	TShengliStockTimeType				TradeRecvSleepTime;
	///交易处理异步睡眠时间（填写时间大于等于0，单位为us，默认为0）
	TShengliStockTimeType				TradeProcSleepTime;
	///查询接收睡眠时间（填写时间大于等于0，单位为us，默认为0）
	TShengliStockTimeType				QueryRecvSleepTime;
	///查询处理异步睡眠时间（填写时间大于等于0，单位为us，默认为0）
	TShengliStockTimeType				QueryProcSleepTime;
	///是否开启自动重连（不自动重连为NOT_AUTO_RECONN，自动重连为AUTO_RECONN，，默认为不自动重连）
	TShengliStockReconnType				IsReconn;
	///自动重连时间间隔（写时间大于等于5，单位为s，默认为5s）
	TShengliStockTimeType				ReconnTime;
	///自动重连优先尝试重连当前断开连接的次数（填写0为从连接表获取下一个连接地址，大于0为重连断连连接，默认为1）
	TShengliStockCountType				ReconnCurCount;
	///使用tcp_direct模式(只支持linux,windows无效，关闭为SWITCH_CLOSE， 开启为SWITCH_OPEN，默认为关闭)
	TShengliStockSwitchType				UseTcpDirect;
	///tcp_direct指定网卡名(tcpdirect开启时有效)
	TShengliStockEthNameType			EthName;
	/**
	 * 是否在API中创建UDP连接对象(NO_CREATE_TRADE_UDP_CONN:表示不创建, CREATE_TRADE_UDP_CONN:表示创建, 默认创建, 
	 * 如果想自定义设置本地udp的ip和port信息, 请将该标志位设置成NO_CREATE_TRADE_UDP_CONN)
	 */
	TShengliStockNeedCreateTradeUdpConnType	CreateTradeUdpConnFlag;
	/// 调用下单的时候，内部是否加锁。	
	TShengliEnterLockFlag				EnterOrderLock ; 

	CShengliStockConnConfigField()
	{
		TradeRecvNum = -1;
		TradeProcNum = -1;
		QueryRecvNum = -1;
		QueryProcNum = -1;
		TradeSyncMethod = SOCKET_THREAD_SYNC;
		QuerySyncMethod = SOCKET_THREAD_SYNC;
		TradeRecvSleepTime = 0;
		TradeProcSleepTime = 0;
		QueryRecvSleepTime = 0;
		QueryProcSleepTime = 0;
		IsReconn = NOT_AUTO_RECONN;
		
		ReconnTime = 5;
		ReconnCurCount = 1;
		UseTcpDirect = SWITCH_CLOSE;
		EthName[0] = 0x00  ;   
		CreateTradeUdpConnFlag = CREATE_TRADE_UDP_CONN;
		EnterOrderLock = SHENGLI_STOCK_Enter_order_lock ;  
	}
};

///登录请求
struct CShengliStockReqUserLoginField
{
	///客户端协议版本号
	TShengliStockProtoVersionType	ProtoVersion;
	///登录名
	TShengliStockLogonIDType		LogonID;
	///密码明文(api内部做加密传输)
	TShengliStockLogonPwdType		Password;
	///客户端mac地址
	TShengliStockClientMacType		ClientMac;
	///客户端类型名称
	TShengliStockClientProdInfoType  ClientProdInfo;
	/// 看穿式APP id 
	TShengliStockAppIDType			AppID; 
	/// 看穿式APP 校验码 
	TShengliStockAuthCodeType		AuthCode; 
	/// 登录模式
	TShengliStockLogonTypeInfoType  LogonType;
	/// opstation
	TShengliOpStation				OpStation;
    /// 委托方式(选填, 如果没有填写的话, 就是根据客户端的类型来区分)
    TShengliStockDelegateType       DelegateType;  

	std::string ToString()
	{
		std::stringstream str ;

		str << "ProtoVersion:" 		<< ProtoVersion;
		str << " LogonID:" 			<< LogonID;
		str << " ClientMac:" 		<< ClientMac;
		str << " ClientProdInfo:" 	<< ClientProdInfo;
		str << " AppID:" 			<< AppID;
		str << " AuthCode:" 		<< AuthCode;
		str << " LogonType:" 		<< LogonType;
		str << " OpStation:" 		<< OpStation;
		str << " DelegateType:" 	<< DelegateType;

		return str.str();
	}

};


///登录请求
struct CShengliStockReqUserLoginNewField
{
	///登录名
	TShengliStockLogonIDType		LogonID;
	///密码明文(api内部做加密传输)
	TShengliStockLogonPwdType		Password;
	/// 登录模式
	TShengliStockLogonTypeInfoType  LogonType;
	
};

///校验资金账户交易密码请求
struct CShengliStockReqFundAccountPwdCheckField
{
	///UserID
	TShengliStockOrigUserIdType				UserID;
	///资金账户
	TShengliStockAccountType				FundAccount;
	///资金账户密码
	TShengliStockLogonPwdType				Pwd;
};

///校验资金账户交易密码响应
struct CShengliStockRespFundAccPwdCheckField
{
	///UserID
	TShengliStockOrigUserIdType				UserID;
	///资金账户
	TShengliStockAccountType				FundAccount;
	///REM登录是否错误
	TShengliStockRemResultCode				RemResultCode;
	///主柜错误号
	TShengliStockResultCode					ResultCode;
	///主柜错误信息
	TShengliStockErrorText					ErrorText;
};

///修改密码请求
struct CShengliStockReqChangePwdField
{
	///用户ID
	TShengliStockUserIDType    UserID;
	///旧密码明文(api内部提供加密)
	TShengliStockLogonPwdType  OldMd5Pwd;
	///新密码明文(api内部提供加密)
	TShengliStockLogonPwdType  NewMd5Pwd;
};

///协议版本号校验回报
struct CShengliStockRespProtoVersionCheckField
{
	///客户端协议版本号
	TShengliStockProtoVersionType ProtoVersion;
};

///客户号列表查询
struct CShengliStockReqQueryClientIDListField
{
	///用户ID
	TShengliStockUserIDType    UserID;
};

///资金账号列表查询
struct CShengliStockReqQueryAccountListField
{
	///用户ID
	TShengliStockUserIDType    UserID;
	///客户号
	TShengliStockClientIdType  ClientID;
};

///股东账户列表查询
struct CShengliStockReqQueryTradeAccountListField
{
	///用户ID
	TShengliStockUserIDType    UserID;
	///客户号
	TShengliStockClientIdType  ClientID;
};

///证券代码列表查询
struct CShengliStockReqQuerySecurityCodeField
{
	///用户ID
	TShengliStockUserIDType				UserID;
	///要查询的证券类型
	TShengliStockSecurityTypeType		SecurityType;
};

///ETF成份股查询
struct CShengliStockReqQueryEtfMemberField
{
	///用户ID
	TShengliStockUserIDType			UserID;
	///ETF证券代码
	TShengliStockSymbolType			SecurityCode;
	///交易所
	TShengliStockExchangeIDType	ExchID;
};

///期权细节查询
struct CShengliStockReqQueryOptionDetailField
{
	///用户ID
	TShengliStockUserIDType			UserID;
	///ETF证券代码
	TShengliStockSymbolType			UnderlyingSecurityCode;
	///交易所
	TShengliStockExchangeIDType		ExchID;
};

///账户费率查询
struct CShengliStockReqQueryAccountTradeFeeField
{
	///用户ID
	TShengliStockUserIDType    UserID;
	///客户号
	TShengliStockClientIdType  ClientID;
};

///仓位查询
struct CShengliStockReqQueryPositionField
{
	///用户ID
	TShengliStockUserIDType    UserID;
	///客户号
	TShengliStockClientIdType  ClientID;
	///合约信息(过滤期权持仓合约信息, 不填写的话, 不过滤)
	TShengliStockSymbolType        		SecurityCode;
	///持仓方向(过滤期权仓位持仓方向, 填写0的话, 不过滤)
	TShengliStockPosDirectionType  		PosDir;
    ///认购合约还是认沽合约(过滤认购或认沽合约类型, 填写0的话, 不过滤)
    TShengliOptionSymbolCallOrPutType 	CallOrPut;
	///组合策略(过滤组合持仓查询的组合策略, 填写0的话, 不过滤)
	TShengliStockCombStrategyType  		CombStrategyType;
};



///交易所席位连接查询请求
struct CShengliStockReqQueryExchSessionField
{
	///用户ID
	TShengliStockUserIDType    UserID;
};

/// 连接主席的连接信息
struct CShengliStockConnMasterField
{
	// 扩展字段版本
	int 	ExVersion ;
	///经纪公司代码
	char	BrokerID[16];
	///用户代码
	char	UserID[16];
	///密码
	char	Password[48];
	///用户端产品信息
	char	UserProductInfo[16];
	///接口端产品信息
	char	InterfaceProductInfo[16];
	///协议信息
	char	ProtocolInfo[16];
	/// authCode
	char	AuthCode[32];
	/// app id
	char	AppId[48];
	///投资者代码
	char	InvestorID[32];
	///投资单元代码
	char	InvestUnitID[24];
	///保留字段
	char	reserve1[32];
} ;

///查询标的券数请求
struct CShengliStockReqUnderlyingSymbolQtyField
{
	///用户ID
	TShengliStockUserIDType			UserID;
	///客户号
	TShengliStockClientIdType		ClientID;
	///资金账号
	TShengliStockAccountType		FundAccount;
	///交易所
	TShengliStockExchangeIDType		ExchangeID;
	///代码
	TShengliStockSymbolType			SecurityCode;
	///请求ID
	TShengliStockRequestIDType		RequestID;
	///交易密码
	TShengliStockTradePasswd64		Password;
	///查询的类型
	TShengliStockQueryStockQtyType	StockType ;
};

///查询主席账户可用资金
struct CShengliStockReqQryChairmanAcctAvailBpFiled
{
	///用户ID
	TShengliStockUserIDType			UserID;
	///客户号
	TShengliStockClientIdType		ClientID;
	///资金账号
	TShengliStockAccountType		FundAccount;
	///货币类型
	TShengliCurrencyType		    CurrencyType;
	///请求ID
	TShengliStockRequestIDType		RequestID;
    ///交易密码
    TShengliStockTradePasswd64		Password;
};

/// 查询向其它节点划出资金的列表
struct CShengliStockTrasnBpQueryField
{
	TShengliStockUserIDType			UserID;
	TShengliStockClientIdType		ClientID;
	TShengliStockAccountType		FundAccount;
};

///登录请求回应
struct CShengliStockRespUserLoginField
{
	///客户端协议版本号
	TShengliStockProtoVersionType		ProtoVersion;
	///登录是否错误
	TShengliStockLogonResultType		Result;
	///Session
	TShengliStockLogonIDType			Session;
	///用户ID
	TShengliStockUserIDType				UserID;
	///交易日
	TShengliStockTradingDateType		TradingDate;
	///该用户下单目前最大的编号
	TShengliStockClientOrderTokenType	MaxToken;
	///默认的客户号
	TShengliStockClientIdType			DefClientID;
	///计算实虛值标记
	TShengliStockReferancePriceMode		OptMoneyInOutFlag ;
	/// 同步的时候 rem Trader 标记
	TShengli8ByteReserved				ChairmanSyncTradeFlag;
	//保留字段
	TShengli8ByteReserved				Reserved[3];
	//登录名
	TShengliStockLogonIDType			LogonID;
	// 行权是否验仓 
	TShengliExerciseCheckPosType		ExerciseCheckPos ;
	//保留字段
	TShengli8ByteReserved				Reserved1[6];
	//错误原因
	TShengliStockTextType				MsgText;

	std::string ToString()
	{
		std::stringstream str ;

		str << "ProtoVersion:" 			<< ProtoVersion;
		str << " Result:" 				<< Result;
		str << " Session:" 				<< Session;
		str << " UserID:" 				<< UserID;
		str << " TradingDate:" 			<< TradingDate;
		str << " MaxToken:" 			<< MaxToken;
		str << " DefClientID:" 			<< DefClientID;
		str << " OptMoneyInOutFlag:" 	<< OptMoneyInOutFlag ;
		str << " ChairmanSyncTradeFlag:"<< ChairmanSyncTradeFlag;
		str << " LogonID:" 				<< LogonID;
		str << " ExerciseCheckPos:" 	<< ExerciseCheckPos ;
		str << " MsgText:" 				<< MsgText;

		return str.str();
	}
};

///修改密码响应
struct CShengliStockRespChangePwdField
{
	///用户ID
	TShengliStockUserIDType					UserID;
	///修改密码是否成功
	TShengliStockChangePasswordResultType	Result;
};


struct CShengliStockCombLegField
{
	TShengliStockSymbolType 			LegSecurityID;		///<	成份合约代码（期权code）
	TShengliStockExchangeIDType			Exchange;				///<	交易所
	TShengliStockPosDirectionType		LegPosDir;			///<	持仓方向
	TShengliStockQtyType				LegOrderQty;			////<	成份合约数量

	std::string ToString()
	{
		std::stringstream str ;

		str << " LegSecurityID:"	<< LegSecurityID;
		str << " Exchange:" 		<< Exchange;
		str << " LegPosDir:" 		<< LegPosDir;
		str << " LegOrderQty:" 		<< LegOrderQty;

		return str.str() ;
	}

};

/// 期权组合，折分持仓订单扩展
struct CShengliStockExternCombOrder
{
	TShengliStockSecondaryOrderType		SecondaryOrderID; ///<	组合策略流水号， 16位有效	构建组合申报时填全 0 ，解除组合申报时填写拟解除组合对应的组合流水号（构建组合申报时返回的执行报告中的OrderID）
	TShengliStockSymbolType		StrategyID;		///<	组合策略编码
	unsigned char				Nolegs;			///<	成分合约个数（最多支持4，目前市场最多是2）


	std::string ToString()
	{
		std::stringstream str ;

		str << " SecondaryOrderID:"	<< SecondaryOrderID;
		str << " StrategyID:" 		<< StrategyID;
		str << " Nolegs:" 			<< Nolegs;
		return str.str() ;
	}


};

///REM订单接受, 订单rewind响应
struct CShengliStockOrderAcceptedField
{
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户端编号
	TShengliStockClientOrderTokenType	ClOrdToken;
	///客户号
	TShengliStockClientIdType			ClientID;
	///证券类型
	TShengliStockSecurityTypeType		SecurityType;
	///证券子类型
	TShengliStockSecurityTypeType		SecuritySubType;	
	///资金账号
	TShengliStockAccountType				FundAccount;
	///交易所
	TShengliStockExchangeIDType			ExchID;
	///方向
	TShengliStockSideType				Side;
	///数量
	TShengliStockQtyType					OrderQty;
	///最小成交数量
	TShengliStockQtyType					MinQty;
	///订单类型
	TShengliStockPriceTypeType			PriceType;
	///市价单时有效,最多成交价位数,0表示不限
	TShengliStockMaxPriceLevelsType		MaxPriceLevels;
	///单子的存活时间
	TShengliStockTIFType					TIF;
	///价格
	TShengliStockOrderPriceType			Price;
	///止损价
	TShengliStockOrderPriceType			StopPrice;
	///代码
	TShengliStockSymbolType				SecurityCode;
	///交易类型
	TShengliStockCashMarginFlagType		CashMarginFlag;
	///会话ID,不关心时填0即可
	TShengliStockSessionIDType			SessionID;
	///会话模式
	TShengliStockSessoinSelModeType		SessionSelMode;
	///下单时候的UserInfo
	TShengliStockUserInfo1Type			UserInfo1;
	TShengliStockUserInfoType			UserInfo2;
	///REM系统单cluster唯一编号
	TShengliStockOrderIDType    OrderID;
	///交易所单号
	TShengliStockExchangeOrderIDType ExchangeOrderID;
	///交易所接受标志
	TShengliStockExchangeAcceptFlagType ExchangeAcceptFlag;
	///订单状态
	TShengliStockOrderStatusType OrderState;
	///被动单/外部单标志
	TShengliStockPassiveOrderFlagType PassiveOrderFlag;
	///收到订单的时间，单位为纳秒
	TShengliStockTimeStampType   RecvTimestamp;
	///REM内核(硬件)处理完毕接受的时间戳，和开始发往交易所的时间戳相同
	TShengliStockTimeStampType   AcceptTimestamp;
	///REM系统收到交易所接受的时间戳
	TShengliStockTimeStampType   ExchangeAcceptTimestamp;
	///交易所接受时，交易所给出的时间戳
	TShengliStockTimeStampType  ExchangeTransTimestamp;
	///如果订单已经关闭，订单关闭的时间戳
	TShengliStockTimeStampType  ClosedTimestamp;
	///总成交量
	TShengliStockQtyType   FilledQty;
	///--期权扩展字段--///
	///期权合约过期日
	TShengliStockTradingDateType ExpireDate;
	///期权标的证券代码
	TShengliStockSymbolType  UnderlyingSecurityCode;
	///期权合约账户代码
	TShengliStockContractAccountCodeType ContractAccountCode;
	///期权合约代码
	TShengliStockContractIDType ContractID;
	///交易所
	TShengliStockExchangeIDType UnderlyingExchID;
	///期权看涨看跌
	TShengliStockCallOrPutType CallOrPut;
	///期权行权价
	TShengliStockOrderPriceType StrikePrice;

	/// 只要不为0，就是强平的原因。
	TShengliStockForceCoverFlag	ForceCoverFlag;

	// 多腿信息	
	CShengliStockExternCombOrder	Extern;	// 扩展信息
	CShengliStockCombLegField		Leg[4];	// 多腿信息，最多4腿
	
	///委托方式
	TShengliStockDelegateType       Delegatetype;  
	
	// 组合单边平仓里面的组合ID
	TShengliStockSecondaryOrderType		SecondaryOrderID;


	std::string ToString()
	{
		std::stringstream str ;

		str << " UserID:" 					<< UserID;
		str << " ClOrdToken:" 				<< ClOrdToken;
		str << " ClientID:" 				<< ClientID;
		str << " SecurityType:" 			<< SecurityType;
		str << " SecuritySubType:" 			<< SecuritySubType;
		str << " FundAccount:" 				<< FundAccount;
		str << " ExchID:" 					<< ExchID;
		str << " Side:" 					<< Side;
		str << " OrderQty:" 				<< OrderQty;
		str << " MinQty:" 					<< MinQty;
		str << " PriceType:" 				<< PriceType;
		str << " MaxPriceLevels:" 			<< MaxPriceLevels;
		str << " TIF:" 						<< TIF;
		str << " Price:" 					<< Price.get_double();
		str << " StopPrice:" 				<< StopPrice.get_double();
		str << " SecurityCode:" 			<< SecurityCode;
		str << " CashMarginFlag:" 			<< CashMarginFlag;
		str << " SessionID:" 				<< SessionID;
		str << " SessionSelMode:" 			<< SessionSelMode;
		str << " UserInfo1:" 				<< UserInfo1;
		str << " UserInfo2:" 				<< UserInfo2;
		str << " OrderID:" 					<< OrderID;
		str << " ExchangeOrderID:" 			<< ExchangeOrderID;
		str << " ExchangeAcceptFlag:" 		<< ExchangeAcceptFlag;
		str << " OrderState:" 				<< OrderState;
		str << " PassiveOrderFlag:" 		<< PassiveOrderFlag;
		str << " RecvTimestamp:" 			<< RecvTimestamp;
		str << " AcceptTimestamp:" 			<< AcceptTimestamp;
		str << " ExchangeAcceptTimestamp:" 	<< ExchangeAcceptTimestamp;
		str << " ExchangeTransTimestamp:" 	<< ExchangeTransTimestamp;
		str << " ClosedTimestamp:" 			<< ClosedTimestamp;
		str << " FilledQty:" 				<< FilledQty;
		str << " ExpireDate:" 				<< ExpireDate;
		str << " UnderlyingSecurityCode:" 	<< UnderlyingSecurityCode;
		str << " ContractAccountCode:" 		<< ContractAccountCode;
		str << " ContractID:" 				<< ContractID;
		str << " UnderlyingExchID:" 		<< UnderlyingExchID;
		str << " CallOrPut:" 				<< CallOrPut;
		str << " StrikePrice:" 				<< StrikePrice.get_double();
		str << " ForceCoverFlag:" 			<< ForceCoverFlag;

		if ( Extern.Nolegs > 0 )
		{
			str << " Extern:{" 	<< Extern.ToString() ;
			for( int i=0; i<Extern.Nolegs; ++i )
			{
				str << " Leg[" << i << "]" ;
				str << "{" << Leg[i].ToString() << "}";
			}
			str << "}" ;
		}

		str << " SecondaryOrderID:" << SecondaryOrderID ; 

		return str.str();
	}
};

///成交回报, 成交rewind响应
struct CShengliStockOrderExecedField
{
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户端编号
	TShengliStockClientOrderTokenType	ClOrdToken;
	///客户号
	TShengliStockClientIdType			ClientID;
	///资金账号
	TShengliStockAccountType				FundAccount;
	///REM系统单cluster唯一编号
	TShengliStockOrderIDType    OrderID;
	///REM系统cluster唯一成交编号
	TShengliStockExecIDType    ExecID;
	///本次成交价
	TShengliStockOrderPriceType LastPrice;
	///本次成交量
	TShengliStockQtyType LastQty;
	///被动成交标志
	TShengliStockExecPassiveFlagType PassiveFlag;
	///交易所单号
	TShengliStockExchangeOrderIDType ExchangeOrderID;
	///交易所成交编号
	TShengliStockExchangeExecIDType  ExchangeExecID;
	///交易所成交时间戳
	TShengliStockTimeStampType ExchangeTimestamp;
	///收到订单的时间
	TShengliStockTimeStampType ExecTimestamp;
	
	// 多腿信息	
	CShengliStockExternCombOrder	Extern;	// 扩展信息

	CShengliStockCombLegField		Leg[4];	// 多腿信息，最多4腿
	TShengliStockSideType			Side;	// 买卖方向
	TShengliStockSymbolType			SecuCode; // 合约编码
	// 组合单边平仓里面的组合ID
	TShengliStockSecondaryOrderType		SecondaryOrderID;
	

	std::string ToString()
	{
		std::stringstream str ;

		str << " UserID:" 				<< UserID;
		str << " ClOrdToken:" 			<< ClOrdToken;
		str << " ClientID:" 			<< ClientID;
		str << " FundAccount:" 			<< FundAccount;
		str << " OrderID:" 				<< OrderID;
		str << " ExecID:" 				<< ExecID;
		str << " LastPrice:" 			<< LastPrice.get_double();
		str << " LastQty:" 				<< LastQty;
		str << " PassiveFlag:" 			<< PassiveFlag;
		str << " ExchangeOrderID:" 		<< ExchangeOrderID;
		str << " ExchangeExecID:" 		<< ExchangeExecID;
		str << " ExchangeTimestamp:" 	<< ExchangeTimestamp;
		str << " ExecTimestamp:" 		<< ExecTimestamp;

		if ( Extern.Nolegs > 0 )
		{
			str << " Extern:{" 	<< Extern.ToString() ;
			for( int i=0; i<Extern.Nolegs; ++i )
			{
				str << " Leg[" << i << "]" ;
				str << "{" << Leg[i].ToString() << "}";
			}
			str << "}" ;
		}

		str << " Side:" 				<< Side;
		str << " SecuCode:" 			<< SecuCode;
		str << " SecondaryOrderID:" 	<< SecondaryOrderID;

		return str.str() ;
	}

};

///撤单成功/撤单请求
struct CShengliStockOrderCxledField
{
	///用户ID,如果是市场方向主动发起的撤单，该值填0。
	TShengliStockUserIDType				UserID;
	///客户端编号
	TShengliStockClientOrderTokenType	ClOrdToken;
	///客户号
	TShengliStockClientIdType			ClientID;
	///资金账号
	TShengliStockAccountType				FundAccount;
	///盛立系统产生的单子号
	TShengliStockOrderIDType             OrigOrderID;
	///要撤订单的ClOrdToken
	TShengliStockClientOrderTokenType    OrigClOrdToken;
	///单子取消的数量
	TShengliStockQtyType                 LeavesQty;

	///REM接受撤单请求并发往交易所的时间戳
	TShengliStockTimeStampType AcceptTimestamp;
	///REM处理撤单成功的时间戳
	TShengliStockTimeStampType CxledTimestamp;
	///交易所提供的撤单时间戳
	TShengliStockTimeStampType ExchangeTransTimestamp;
	///交易所单号
	TShengliStockExchangeOrderIDType ExchangeOrderID;
	///撤单请求发送的UserID
	TShengliStockUserIDType OrigUserID;
	///撤单时该订单已成交数量
	//TShengliStockQtyType  FilledQty;
	///交易所
	TShengliStockExchangeIDType ExchID;
	///被动撤单标志
	TShengliStockOrderCxlPassiveFlagType PassiveFlag;
	///撤单状态标志
	TShengliStockCxlReqStatusType	CxlReqStatus;
	///委托方式
	TShengliStockDelegateType       Delegatetype;  

	
	std::string ToString()
	{
		std::stringstream str ;

		str << " UserID:" 					<< UserID ;
		str << " ClOrdToken:" 				<< ClOrdToken;
		str << " ClientID:" 				<< ClientID;
		str << " FundAccount:" 				<< FundAccount;
		str << " OrigOrderID:" 				<< OrigOrderID;
		str << " OrigClOrdToken:" 			<< OrigClOrdToken;
		str << " LeavesQty:" 				<< LeavesQty;
		str << " AcceptTimestamp:" 			<< AcceptTimestamp;
		str << " CxledTimestamp:" 			<< CxledTimestamp;
		str << " ExchangeTransTimestamp:" 	<< ExchangeTransTimestamp;
		str << " ExchangeOrderID:" 			<< ExchangeOrderID;
		str << " OrigUserID:" 				<< OrigUserID;
		str << " ExchID:" 					<< ExchID;
		str << " PassiveFlag:" 				<< PassiveFlag;
		str << " CxlReqStatus:" 			<< CxlReqStatus;
		str << " Delegatetype:" 			<< Delegatetype;


		 return str.str() ;
	}

};

///客户号列表查询响应
struct CShengliStockClientIDListField
{
	///请求ID
	TShengliStockRequestIDType		RequestID;
	///用户ID
	TShengliStockUserIDType			UserID;
	///客户号
	TShengliStockClientIdType		ClientID;
	///客户名称
	TShengliStockClientNameType		ClientName;
	///营业部
	TShengliStockBranchIdType		BranchID;
};

///业务行为权限结构体
struct CShengliStockBizPrevilegeBody
{
	///二级市场交易权限
	TShengliPermission		Lev2MarketPer;
	///债券撮合业务权限
	TShengliPermission		BondMatchPer;
	///债券质押式回购权限
	TShengliPermission		BondPledgeBuybackPer;
	///单市场ETF申赎权限
	TShengliPermission		SigMarketEtfPer;
	///跨市场ETF申赎权限
	TShengliPermission		CrossMaketEtfPer;
	///跨境ETF申赎权限
	TShengliPermission		CrossBorderEtfPer;
	///港股通权限
	TShengliPermission		HkStockSharePer;
};

///品种权限结构体
struct CShengliStockVarietyPrevilegeBody
{
	///A股权限
	TShengliPermission		AStockPer;
	///国债权限
	TShengliPermission		NationalDebtPer;
	///地方债权限
	TShengliPermission		LocalDebtPer;
	///企业债权限
	TShengliPermission		EnterpriseDebtPer;
	///公司债权限
	TShengliPermission		CompDebtPer;
	///金融债权限
	TShengliPermission		FinancialDebtPer;
	///可转换债权限
	TShengliPermission		ConvertibleBondPer;
	///可交换公司债权限
	TShengliPermission		ExchCompDebtPer;
	///可交换私募债权限
	TShengliPermission		ExchPriDebtPer;
	///私募债权限
	TShengliPermission		PriDebtPer;
	///次级债权限
	TShengliPermission		SecondaryDebtPer;
	///资产支持证券权限
	TShengliPermission		AbSecurityPer;
	///证券公司短期债权限
	TShengliPermission		SecuCompShortDebtPer;
	///LOF基金权限
	TShengliPermission		LofFundPer;
	///封闭式基金权限
	TShengliPermission		ClosedFundPer;
	///单市场ETF权限
	TShengliPermission		SigMarketEtfVarPer;
	///跨市场ETF权限
	TShengliPermission		CrossMarketEtfVarPer;
	///跨境ETF权限
	TShengliPermission		CrossBorderEtfVarPer;
	///实物债券ETF权限
	TShengliPermission		EntityBondEtfPer;
	///现金债券ETF权限
	TShengliPermission		CashBondEtfPer;
	///货币ETF权限
	TShengliPermission		CurrencyEtfPer;
	///黄金ETF权限
	TShengliPermission		GoldEtfPer;
	///跨境LOF权限
	TShengliPermission		CrossBorderLofPer;
};

///资金账户列表查询响应
struct CShengliStockAccountListField
{
	///请求ID
	TShengliStockRequestIDType					RequestID;
	///用户ID
	TShengliStockUserIDType						UserID;
	///客户号
	TShengliStockClientIdType					ClientID;
	///资金帐户
	TShengliStockAccountType					FundAccount;
	///资金账户名称
	TShengliStockAccountNameType				FundAccountName;
	///资金帐户类型
	TShengliStockAccountTypeType				FundAccountType;
	///是否支持融资行权
	TShengliStockAccountFinanchingExerciseType	AccountFinanchingExercise;
	///业务行为权限结构体
	CShengliStockBizPrevilegeBody				BizPrevilegeBody;
	///品种权限结构体
	CShengliStockVarietyPrevilegeBody			VarietyPrevilegeBody;
	///资金账户列表查询响应结果
	TShengliStockAcctListQueryResultType		Result;
    ///查询结果内容
    TShengliStockTextType						MsgText;	
	// 行权是否验仓 
	TShengliExerciseCheckPosType				ExerciseCheckStockPos ;	
};

///适当性权限结构体
struct CShengliStockInvestorPrevilegeBody
{
	///市价委托权限
	TShengliPermission					MarketPricePer;
	///买入风险警示股票权限
	TShengliPermission					BuyStStockPer;
	///买入退市股票权限
	TShengliPermission					BuyOutStockPer;
	///创业板权限
	TShengliPermission					StartBoardPer;
	///科创板权限
	TShengliPermission					KechuangBoardPer;
	///分级基金权限
	TShengliPermission					StructuredFundPer;
	///债券市场投资者权限
	TShengliPermission					BondMarketInvestorPer;
	///债券市场合格投资者权限
	TShengliPermission					BondMarketQualifiedPer;
	///债券质押式回购权限
	TShengliPermission					BondPledgeBuybackPer;
	///港股通权限
	TShengliPermission					HkStockSharePer;
	///期权不合格投资者
	TShengliPermission					OptUQIPer;
	///期权一级权限
	TShengliPermission					OptLevel1Per;
	///期权二级权限
	TShengliPermission					OptLevel2Per;
	///期权三级权限
	TShengliPermission					OptLevel3Per;
};

///股东账户列表查询响应
struct CShengliTradeAccountListField
{
	///用户ID
	TShengliStockUserIDType						UserID;
	///客户号
	TShengliStockClientIdType					ClientID;
	///资金帐户
	TShengliStockAccountType					FundAccount;
	///资金帐户类型
	TShengliStockAccountTypeType				FundAccountType;
	///股东账户名称
	TShengliStockTradeAccountType				TradeAccount;
	///股东账户的交易所
	TShengliStockExchangeIDType					Exchange;
	///是否是当前登录的节点绑定的股东账户
	TShengliBindingTradeAcctType				BindingFlag;
	///请求ID
	TShengliStockRequestIDType					RequestID;
	///适当性权限结构体
	CShengliStockInvestorPrevilegeBody			InvestorPrevilegeBody;
	///交易节点
	TShengliTradeNode							TradeNodeID;
};

///原始代码列表查询响应
struct CShengliStockSecurityCodeField
{
	TShengliStockUserIDType					UserID;					///< 用户ID
	TShengliStockExchangeIDType				ExchID;					///< 交易所
	TShengliStockSecurityTypeType			SecurityType;			///< 交易品种
	TShengliStockSecuritySubTypeType		SecuritySubtype;		///< 交易子品种
	TShengliStockSymbolType					SecurityCode;			///< 证券代码
	TShengliStockSymbolNameType				SecurityName;			///< 证券名称
	TShengliStockTradingDateType			ExpireDate;				///< 期权合约过期日	
	TShengliStockSymbolType					UnderlyingSecurityCode;	///< 期权标的证券代码	
	TShengliStockContractAccountCodeType	ContractAccountCode;	///< 期权合约账户代码	
	TShengliStockContractIDType				ContractID;				///< 期权合约代码
	TShengliStockExchangeIDType				UnderlyingExchID;		///< 标的所属交易所	
	TShengliStockCallOrPutType				CallOrPut;				///< 期权看涨看跌	
	TShengliStockOrderPriceType				StrikePrice;			///< 期权行权价
};

///证券代码列表查询响应
struct CShengliStockNormalSecurityCodeField
{
	TShengliStockRequestIDType				RequestID;				///< 请求ID
	TShengliStockUserIDType					UserID;					///< 用户ID
	TShengliStockExchangeIDType				ExchID;					///< 交易所
	TShengliStockSecurityTypeType			SecurityType;			///< 交易品种
	TShengliStockSecuritySubTypeType		SecuritySubtype;		///< 交易子品种
	TShengliStockSymbolType					SecurityCode;			///< 证券代码
	TShengliStockSymbolNameType				SecurityName;			///< 证券名称
	TShengliStockCoverTodayFlagType			CoverTodayFlag;			///< 是否可平今
	TShengliStockCurrencyType				Currency;				///< 货币品种
	TShengliStockAmountType				    ParValue;				///< 面值
	TShengliStockQtyType					BuyMinQty;				///< 买最小数量
	TShengliStockQtyType					SellMinQty;				///< 卖最小数量
	TShengliStockQtyType					MinOrderQty;			///< 单个订单最小委托数量
	TShengliStockQtyType					MaxOrderQty;			///< 单个订单最大委托数量
	TShengliStockOrderPriceType				PreClosePrice;			///< 昨收价
	TShengliStockOrderPriceType				MinTickPrice;			///< 最小价格变动
	TShengliStockOrderPriceType				UpLimitPrice;			///< 涨停价
	TShengliStockOrderPriceType				LowLimitPrice;			///< 跌停价
	TShengliStockIsFinancingType			IsFinancing;			///< 是否可融资
	TShengliStockIsLendingType				IsLending;				///< 是否可融券
	TShengliStockBuyFlagType				BuyFlag;				///< 是否有买权限 		
	TShengliStockLotSizeType				LotSize;				///< 每手的单位数量
};

///期权代码列表查询响应
struct CShengliStockOptionSecurityCodeField
{
	TShengliStockRequestIDType				RequestID;				///< 请求ID
	TShengliStockUserIDType					UserID;					///< 用户ID
	TShengliStockExchangeIDType				ExchID;					///< 交易所
	TShengliStockSecurityTypeType			SecurityType;			///< 交易品种
	TShengliStockSecuritySubTypeType		SecuritySubType;		///< 交易子品种
	TShengliStockSymbolType					SecurityCode;			///< 证券代码
	TShengliStockSymbolNameType				SecurityName;			///< 证券名称
	TShengliStockTradingDateType			ExpireDate;				///< 期权合约过期日	
	TShengliStockSymbolType					UnderlyingSecurityCode;	///< 期权标的证券代码
	TShengliStockSymbolNameType				UnderlyingSecurityName;	///< 期权标的证券名称
	TShengliStockSecurityTypeType			UnderlyingSecurityType;			///< 期权标的交易品种
	TShengliStockSecuritySubTypeType		UnderlyingSecuritySubType;		///< 期权标的交易子品种
	TShengliStockOptionType					OptionType;				///< 期权类型
	TShengliStockVolMultiplerType			VolMultipler;			///< 合约单位
	TShengliStockTradingDateType			StartDate;				///< 期权首个交易日
	TShengliStockTradingDateType			EndDate;				///< 期权最后交易日
	TShengliStockTradingDateType			DeliveryDate;			///< 期权交割日期
	TShengliStockTradingDateType			ExerciseDate;			///< 期权行权日期
	TShengliStockUpdateVersionType			UpdateVersion;			///< 更新版本号
	TShengliStockTotalLongPositionQtyType   TotalLongPosition;		///< 当前合约未平仓数量
	TShengliStockOrderPriceType				SecurityClosePx;		///< 昨日收盘价格
	TShengliStockOrderPriceType				SettlePrice;			///< 昨日结算价格
	TShengliStockOrderPriceType				UnderlyingClosePx;		///< 标的昨日收盘价格
	TShengliStockOrderPriceType				DailyPriceUpLimit;		///< 涨幅上限价格
	TShengliStockOrderPriceType				DailyPriceDownLimit;	///< 跌幅下限价格
	TShengliStockQtyType					LmtMinOrderQty;			///< 限价单个订单最小委托数量
	TShengliStockQtyType					LmtMaxOrderQty;			///< 限价单个订单最大委托数量
	TShengliStockQtyType					MktMinOrderQty;			///< 市价单个订单最小委托数量
	TShengliStockQtyType					MktMaxOrderQty;			///< 市价单个订单最大委托数量
	TShengliStockOrderPriceType				MinTickPrice;			///< 最小价格变动
	TShengliStockContractAccountCodeType	ContractAccountCode;	///< 期权合约账户代码	
	TShengliStockContractIDType				ContractID;				///< 期权合约代码
	TShengliStockExchangeIDType				UnderlyingExchID;		///< 标的所属交易所	
	TShengliStockCallOrPutType				CallOrPut;				///< 期权看涨看跌	
	TShengliStockOrderPriceType				StrikePrice;			///< 期权行权价
	TShengliStockQtyType					LmtBuyOrdMaxFloor; 		///< 限价买最大委托数量	
	TShengliStockQtyType					LmtSellOrdMaxFloor; 	///< 限价卖最大委托数量	
	TShengliStockQtyType					MktBuyOrdMaxFloor; 		///< 市价买最大委托数量	
	TShengliStockQtyType					MktSellOrdMaxFloor; 	///< 市价卖最大委托数量	
};

///ETF成份股查询响应
struct CShengliStockEtfMemberField
{
	///请求ID
	TShengliStockRequestIDType		RequestID;
	///用户ID
	TShengliStockUserIDType			UserID;
	///交易所
	TShengliStockExchangeIDType		ExchID;
	///ETF证券代码
	TShengliStockSymbolType			SecurityCode;
	///交易所
	TShengliStockExchangeIDType		MemberExchID;
	///成份股证券代码
	TShengliStockSymbolType			MemberSecurityCode;
	///成份股数量
	TShengliStockQtyType			Share;
	///现金替代标志
	TShengliStockSubstCashFlagType	SubstCashFlag;
	// 溢价比例
	TShengliStockSubstCashRateType	PermiumRatio;
	// 折价比例
	TShengliStockSubstCashRateType	DiscountRatio;
	// 申购替代金额
	TShengliStockAmountType			CreationCashSubstitute;
	// 赎回替代金额 
	TShengliStockAmountType			RedemptionCashSubstitute;
};

///账户费率查询的响应
struct CShengliStockAccountTradeFeeField
{
	///请求ID
	TShengliStockRequestIDType			RequestID;
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户号
	TShengliStockClientIdType			ClientID;
	///资金帐户类型
	TShengliStockAccountTypeType		AccountType;
	///资金帐户
	TShengliStockAccountType			FundAccount;
	///交易所
	TShengliStockExchangeIDType			ExchID;
	///交易分类
	TShengliStockTradeTypeType			TradeType;
	///仓位方向（暂时不用）
	TShengliStockPosDirectionType		PosDir;
	///费率组合
	TShengliStockFeeIdxType				FeeIdx;
	///按照金额比例收取的费率
	TShengliStockFeeRateType			FeeAmount;
	///按照成交量每股收取的费率
	TShengliStockFeeRateType			FeeQty;
	///支持每笔最小收费
	TShengliStockFeeRateType			FeeMin;
};

///股票/ETF仓位查询的响应
struct CShengliStockNormalPositionField
{
	///请求ID
	TShengliStockRequestIDType			RequestID;
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户号
	TShengliStockClientIdType			ClientID;
	///资金帐户类型
	TShengliStockAccountTypeType		AccountType;
	///资金帐户
	TShengliStockAccountType			FundAccount;
	///交易所
	TShengliStockExchangeIDType			ExchID;
	///证券类型
	TShengliStockSecurityTypeType		SecurityType;
	///证券子类型
	TShengliStockSecuritySubTypeType	SecuritySubType;
	///证券代码
	TShengliStockSymbolType				SecurityCode;
	///初始隔夜仓数量
	TShengliStockPosQtyType				InitOvnPosQty;
	///剩余昨仓, 所持量, 不考虑备兑锁定, 平仓锁定等
	TShengliStockPosQtyType				CurOvnQty;
	///总仓位，包括今仓, 所持量, 不考虑备兑锁定, 平仓锁定等
	TShengliStockPosQtyType				CurQty;
	///总可平仓数量, 考虑所有锁定数量
	TShengliStockPosQtyType				AvailQty;
	///备兑锁定量中昨仓部分
	TShengliStockPosQtyType				OvnCoveredLockedQty;
	///总备兑锁定量
	TShengliStockPosQtyType				CoveredLockedQty;
	///备兑锁定挂单量中，影响昨仓的部分。
	TShengliStockPosQtyType				OvnCoveredLockPendingQty;
	///总备兑锁定挂单量
	TShengliStockPosQtyType				CoveredLockPendingQty;
	///备兑担保量, 即已用于期权备兑仓担保的量
	TShengliStockPosQtyType				CoveredPledgedQty;
	// 备兑不足的量
	TShengliStockPosQtyType				CoveredNotEnoughQty;
	///总备兑解锁挂单量
	TShengliStockPosQtyType				CoveredUnlockPendingQty;
	///总平仓挂单量
	TShengliStockPosQtyType				ClosePosPendingQty;
	/// 持仓均价
	TShengliStockAmountType			    AvgPx;
	/// 行权锁定的数量
	TShengliStockPosQtyType				ExecriseLockedQty;
	/// 行权收付数量
	TShengliStockOptPosQtyType			ExerciseAcceptPayQty;
	/// 当日买入数量
	TShengliStockOptPosQtyType			TodayOpenQty;
    /// 可行权数量
    TShengliStockPosQtyType             CanBeExercisedQty;
    /// 备兑开仓中的数量 
    TShengliStockPosQtyType             CoveredPledgedPendingQty;
	/// 备兑证券可解冻数量
	TShengliStockPosQtyType             CanUnfrzQty;
};

///期权仓位查询的响应
struct CShengliStockOptionPositionField
{
	///请求ID
	TShengliStockRequestIDType			RequestID;
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户号
	TShengliStockClientIdType			ClientID;
	///资金帐户类型
	TShengliStockAccountTypeType AccountType;
	///资金帐户
	TShengliStockAccountType		FundAccount;
	///交易所
	TShengliStockExchangeIDType	ExchID;
	///证券类型
	TShengliStockSecurityTypeType SecurityType;
	///证券子类型
	TShengliStockSecuritySubTypeType SecuritySubType;
	///证券代码
	TShengliStockSymbolType SecurityCode;
	///仓位方向，期权分多头、空头、备兑3种
	TShengliStockPosDirectionType	PositionDirection;
	///初始昨仓
	TShengliStockPosQtyType			InitOvnQty;
	///当前仓位
	TShengliStockPosQtyType			CurQty;
	///当前可平仓位
	TShengliStockPosQtyType			AvailQty;
	/// 当前占用的保证金
	TShengliStockAmountType	        CurMargin;
	/// 当前占用的交易所保证金
	TShengliStockAmountType	        CurExchangeMargin;
	/// 持仓均价
	TShengliStockAmountType			AvgPx;
	///合约买入成本
	TShengliStockAmountType			Bcost;
	///仓位市值
	TShengliStockAmountType 		Mktval;
	///权利金
	TShengliStockAmountType 		Premium;
	/// 在途的开仓数量
	TShengliStockOpeningQtyType 	OpeningQty;
	///在途的平仓数量
	TShengliStockCoveringQtyType 	CoveringQty;
	///在途冻结资金
	TShengliStockAmountType 		OpeningFrozenBp;
	///在途冻结权利金
	TShengliStockAmountType 		OpeningPremium;	
	///< 动态保证金，以最新价计算，带上浮的
	TShengliStockAmountType			OptLastPriceFloatMargin ; 		
	///< 动态保证金，以最新价计算
	TShengliStockAmountType			OptLastPriceMargin ; 
	///当前行权数量 
	TShengliStockPosQtyType			ExerciseQty;
	///组合占用数量
	TShengliStockPosQtyType			CombQty;
	///组合在途冻结数量
	TShengliStockPosQtyType			PendingCombQty;
    ///查询结果
    TShengliStockQueryOptPosResultCode		Result;
};

///交易所连接查询响应
struct CShengliStockExchangeConnectField
{
	///用户ID
	TShengliStockUserIDType         UserID;
	///交易所
	TShengliStockExchangeIDType		ExchID;
	///交易所连接个数，0-255
	TShengliStockSessionCountType   SessionCount;
	///交易所连接代号
	TShengliStockSessionIDListType  SessionID;
};

///客户号资金状态查询响应
struct CShengliStockBpStatusField
{
	///用户ID
	TShengliStockUserIDType 	          UserID;
	///客户号
	TShengliStockClientIdType             ClientID;
	///资金账户
	TShengliStockAccountType 	          FundAccount;
	///初始可用资金
	TShengliStockAmountType 	          InitialBp;
	///当前可用资金
	TShengliStockAmountType 	          AvailableBp;
	///开仓冻结保证金
	TShengliStockAmountType 	          FrozenMargin;
	///开仓冻结权利金
	TShengliStockAmountType 	          FrozenPremium;
	///开仓冻结费用
	TShengliStockAmountType 	          FrozenFee;
	///收权利金
	TShengliStockAmountType 	          IncomePremium;
	///支出权利金
	TShengliStockAmountType 	          OutcomePremium;
	///持仓占用保证金
	TShengliStockAmountType 	          MarginInclRlt;
	///交易所可用资金
	TShengliStockAmountType 	          ExchangeAvailBp;
	///总费用
	TShengliStockAmountType 	          TotalFee;
	///总权益
	TShengliStockAmountType 	          TotalFundBln;
	///请求ID
	TShengliStockRequestIDType            RequestID;
	///市值权益
	TShengliStockAmountType               MarketEquity;
	///日初权益
	TShengliStockAmountType               InitEquity;
	///日初保证金
	TShengliStockAmountType               InitMargin;
	///可取金额
	TShengliStockAmountType               AcceptableAmount;
	///出金条件标识
	TShengliStockOutCashConditionFLagType OutCashConditionFLag;
    /// 资金账户类型
	TShengliStockAccountTypeType		  FundAcctType ;
	// 客户号资金状态查询响应结果
    TShengliStockBpStatusQueryResultType  Result;
	// 客户号资金状态查询响应结果内容
	TShengliStockTextType                 MsgText;
	///行权收付资金
	TShengliStockAmountType				  ExerciseAcptPayAmount;
    // 初始冻结资金(行权冻结资金)
    TShengliStockAmountType               InitFrzBp;
	// 券商预留冻结资金
	TShengliStockAmountType 	          FrozenReserved;
	// 交易所
	TShengliStockExchangeIDType			  ExchangeId ;
	// 自动划拨资金策略风险敞口
	TShengliStockAmountType 	          AutoTransfBpRiskExposure ;
	// 自动划拨资金策略可划出资金
	TShengliStockAmountType 	          CanTransfBp ;
	// 当日入金
	TShengliStockAmountType 	          MasterInFund	 ;
	// 当日出金
	TShengliStockAmountType 	          MasterOutFund	 ; 			
	// 调增金额
	TShengliStockAmountType 	          LmcInFund ; 				
	// 调减金额
	TShengliStockAmountType 	          LmcOutFund	 ; 				
	// 划拨入金
	TShengliStockAmountType 	          TransferInFund	;		
	// 划拨出金    
	TShengliStockAmountType 	          TransferOutFund ; 		
	///交易节点
	TShengliStockNodeId					  NodeId; 
	///自动划拨资金策略计算后维持线
	TShengliStockAmountType				  MainTainVal;
	///自动划拨资金策略计算后风控线
	TShengliStockAmountType				  CordonVal;
};

///查询标的券数请求响应
struct CShengliStockUnderlyingSymbolQtyField
{
	///用户ID
	TShengliStockUserIDType			UserID;
	///客户ID
	TShengliStockClientIdType		ClientID;
	///资金账户
	TShengliStockAccountType		FundAccount;
	///请求ID
	TShengliStockRequestIDType		RequestID;
	///交易所ID
	TShengliStockExchangeIDType		ExchangeID;
	///合约编码
	TShengliStockSymbolType			SecurityCode;
	///可锁定数量
	TShengliStockQtyType			Quantity;
	///查询结果
	TShengliStockResultType			Result;
	///查询结果内容
	TShengliStockTextType			MsgText;
	///查询的类型
	TShengliStockQueryStockQtyType	StockType ;
	///标的持仓数量
	TShengliStockQtyType            TotalPosQty;
};

///查询主席账户可用资金请求响应
struct CShengliStockQryChairmanAcctAvailBpRespFiled
{
	///用户ID
	TShengliStockUserIDType			UserID;
	///客户ID
	TShengliStockClientIdType		ClientID;
	///资金账号
	TShengliStockAccountType		FundAccount;
	///货币类型
	TShengliCurrencyType			CurrencyType;
	///可用资金
	TShengliStockAmountType			AvaibleBp;
	///请求ID
	TShengliStockRequestIDType		RequestID;
	///查询结果
	TShengliStockResultType			Result;
	///查询结果内容
	TShengliStockTextType			MsgText;
};

///查询向交易节点资金划转响应
struct CShengliStockTrasnQueryBpDetailField
{
	///ID
	TShengliStockId				               mID;
	///交易日
	TShengliStockDate			               mTradingDate;
	///客户号
	TShengliStockClientIdType	               mClientID;
	///资金账号
	TShengliStockAccountType	               mFundAccount;
	///交易所
	TShengliStockExchangeIDType	               mExchange;
	///资金类型
	TShengliStockAmountType		               mOutAmount;
	///查询时间
	TShengliStockDatetime		               mUpDt;
	///查询结果
	TShengliStockTransfBpDetailQueryResultType mResult;
	///查询结果内容
	TShengliStockTextType		               mMsgText;
};

/// 期权组合策略仓位查询的响应
struct CShengliStockOptionCombStrategyPositionField
{
	/// 用户ID
	TShengliStockUserIDType				m_UserID;			
	// 客户号
	TShengliStockClientIdType			m_CustID;
	// 资金账户
	TShengliStockAccountType			m_FundAccount;
	// 交易所
	TShengliStockExchangeIDType			m_exchange_id;
	// 交易账户
	TShengliStockTradeAccountType		m_trade_acct;
	// 组合ID
	TShengliStockExchangeOrderIDType	m_comb_id;
	// 今昨标记
	TShengliStockPosDayType				m_day_type;
	// 组合类型
	TShengliStockSymbolType				m_comb_strategy_id;
	// 标的物
	TShengliStockSymbolType				m_underlying_secu_code;
	// 组合数量
	TShengliStockPosQtyType				m_share;
	// 冻结中数量 
	TShengliStockPosQtyType				m_frz_share;
	TShengliStockAmountType				m_margin;
	// 腿的个数
	TShengliStockPosQtyType				m_leg_count;
	// 多腿
	struct
	{
		// 合约代码
		TShengliStockSymbolType			m_secu_code;
		// 持仓方向
		TShengliStockPosDirectionType	m_pos_dir;
		// 初始数量 
		TShengliStockPosQtyType			m_init_share;
		// 当前数量 
		TShengliStockPosQtyType			m_share;
		// 单腿保证金
		TShengliStockAmountType			m_margin;
	} m_leg[4];
	// 初始数量 
	TShengliStockPosQtyType				m_init_share;
};

///客户号订单rewind完成消息
struct CShengliStockOrderRewindFinishField
{
	///用户ID
	TShengliStockUserIDType    UserID;
	///客户号
	TShengliStockClientIdType  ClientID;
};

///客户号订单成交完成消息
struct CShengliStockExecRewindFinishField
{
	///用户ID
	TShengliStockUserIDType    UserID;
	///客户号
	TShengliStockClientIdType  ClientID;
};

///客户号订单撤销请求完成消息
struct CShengliStockCxlReqRewindFinishField
{
	///用户ID
	TShengliStockUserIDType    UserID;
	///客户号
	TShengliStockClientIdType  ClientID;
};

///交易信息rewind请求
struct CShengliStockReqTradeInfoRewindField
{
	///用户ID
	TShengliStockUserIDType    UserID;
	///客户号
	TShengliStockClientIdType  ClientID;
};

///通用消息
struct CShengliStockCommonMsgField
{
	TShengliStockErrCodeType		ErrCode;
	TShengliStockDisconnFlag		DisconnFlag;
	TShengliStockResultText			Reason;
};

///REM期权做市订单接受
struct CShengliStockQuoteOrderAcceptedField
{
	///消息index
	TShengliStockMsgIndexType			MsgIndex;
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户端编号
	TShengliStockClientOrderTokenType	ClOrdToken;
	///客户号
	TShengliStockClientIdType			ClientID;
	///资金账号
	TShengliStockAccountType			FundAccount;
	///申报类型
	TShengliQuoteReqType				ReqType;
	///交易所
	TShengliStockExchangeIDType			ExchID;
	///代码
	TShengliStockSymbolType				SecurityCode;
	///证券类型
	TShengliStockSecurityTypeType		SecurityType;
	///证券子类型
	TShengliStockSecurityTypeType		SecuritySubType;
	///盘后定价交易标志
	TShengliStockPfpFlagType			PfpFlag;
	///REM系统单cluster唯一编号
	TShengliStockOrderIDType			OrderID;
	///价格
	TShengliStockOrderPriceType			AskPrice;
	///数量
	TShengliStockQtyType				AskQty;
	///方向
	TShengliQuoteSideType				AskSide;
	///订单状态
	TShengliStockOrderStatusType		AskOrderState;
	///价格
	TShengliStockOrderPriceType			BidPrice;
	///数量
	TShengliStockQtyType				BidQty;
	///方向
	TShengliQuoteSideType				BidSide;
	///订单状态
	TShengliStockOrderStatusType		BidOrderState;
	///REM内核(硬件)处理完毕接受的时间戳，和开始发往交易所的时间戳相同
	TShengliStockTimeStampType			AcceptTimestamp;
	///交易所接受时，交易所给出的时间戳
	TShengliStockTimeStampType			ExchangeTransTimestamp;
	///REM系统收到交易所接受的时间戳
	TShengliStockTimeStampType			ExchangeAcceptTimestamp;
	///被动单/外部单标志
	TShengliStockPassiveOrderFlagType	PassiveOrderFlag;
	///交易所接受标志
	TShengliStockExchangeAcceptFlagType ExchangeAcceptFlag;
	/// 8011
	TShengliStockExchangeOrderTokenType	ExchangeOrderToken;
	/// opstation
	TShengliStockOpstationType			OpStation;
	///UserInfo
	TShengliStockUserInfoType2			UserInfo;
	///ExchangeUserinfo
	TShengliStockExchangeUserInfoType	ExchangeUserinfo;
	///委托方式
	TShengliStockDelegateType			Delegatetype;
};

///REM期权做市订单交易所接受
struct CShengliStockQuoteOrderExchAcceptedField
{
	///消息index
	TShengliStockMsgIndexType			MsgIndex;
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户端编号
	TShengliStockClientOrderTokenType	ClOrdToken;
	///客户号
	TShengliStockClientIdType			ClientID;
	///资金账号
	TShengliStockAccountType			FundAccount;
	///申报类型
	TShengliQuoteReqType				ReqType;
	///交易所
	TShengliStockExchangeIDType			ExchID;
	///代码
	TShengliStockSymbolType				SecurityCode;
	///证券类型
	TShengliStockSecurityTypeType		SecurityType;
	///证券子类型
	TShengliStockSecurityTypeType		SecuritySubType;
	///盘后定价交易标志
	TShengliStockPfpFlagType			PfpFlag;
	///REM系统单cluster唯一编号
	TShengliStockOrderIDType			OrderID;
	///交易所单号
	TShengliStockExchangeOrderIDType	ExchangeOrderID;
	///价格
	TShengliStockOrderPriceType			AskPrice;
	///数量
	TShengliStockQtyType				AskQty;
	///方向
	TShengliQuoteSideType				AskSide;
	///订单状态
	TShengliStockOrderStatusType		AskOrderState;
	///价格
	TShengliStockOrderPriceType			BidPrice;
	///数量
	TShengliStockQtyType				BidQty;
	///方向
	TShengliQuoteSideType				BidSide;
	///订单状态
	TShengliStockOrderStatusType		BidOrderState;
	///原订单的撤单状态
	TShengliStockMarketCxlReqStatusType		CxlReqStatus;
	///被撤卖单的orderid
	TShengliStockOrderIDType			AskOriOrderID;
	///被撤卖单的userid
	TShengliStockUserIDType				AskOriUserID;
	///被撤卖单的原始客户订单编号
	TShengliStockClientOrderTokenType	AskOriClOrdToken;
	///数量
	TShengliStockQtyType				AskLeavesQty;
	///被撤买单的orderid
	TShengliStockOrderIDType			BidOriOrderID;
	///被撤买单的userid
	TShengliStockUserIDType				BidOriUserID;
	///被撤买单的原始客户订单编号
	TShengliStockClientOrderTokenType	BidOriClOrdToken;
	///数量
	TShengliStockQtyType				BidLeavesQty;
	///REM内核(硬件)处理完毕接受的时间戳，和开始发往交易所的时间戳相同
	TShengliStockTimeStampType			AcceptTimestamp;
	///交易所接受时，交易所给出的时间戳
	TShengliStockTimeStampType			ExchangeTransTimestamp;
	///REM系统收到交易所接受的时间戳
	TShengliStockTimeStampType			ExchangeAcceptTimestamp;
	///被动单/外部单标志
	TShengliStockPassiveOrderFlagType	PassiveOrderFlag;
	///交易所接受标志
	TShengliStockExchangeAcceptFlagType ExchangeAcceptFlag;
	/// 8011
	TShengliStockExchangeOrderTokenType	ExchangeOrderToken;
	///UserInfo
	TShengliStockUserInfoType2			UserInfo;
	///ExchangeUserinfo
	TShengliStockExchangeUserInfoType	ExchangeUserinfo;
};

///REM期权做市订单拒绝
struct CShengliStockQuoteOrderRejectedField
{
	///消息index
	TShengliStockMsgIndexType			MsgIndex;
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户端编号
	TShengliStockClientOrderTokenType	ClOrdToken;
	///客户号
	TShengliStockClientIdType			ClientID;
	///资金账号
	TShengliStockAccountType			FundAccount;
	///申报类型
	TShengliQuoteReqType				ReqType;
	///交易所
	TShengliStockExchangeIDType			ExchID;
	///代码
	TShengliStockSymbolType				SecurityCode;
	///证券类型
	TShengliStockSecurityTypeType		SecurityType;
	///证券子类型
	TShengliStockSecurityTypeType		SecuritySubType;
	///盘后定价交易标志
	TShengliStockPfpFlagType			PfpFlag;
	///REM系统单cluster唯一编号
	TShengliStockOrderIDType			OrderID;
	///价格
	TShengliStockOrderPriceType			AskPrice;
	///数量
	TShengliStockQtyType				AskQty;
	///方向
	TShengliQuoteSideType				AskSide;
	///订单状态
	TShengliStockOrderStatusType		AskOrderState;
	///价格
	TShengliStockOrderPriceType			BidPrice;
	///数量
	TShengliStockQtyType				BidQty;
	///方向
	TShengliQuoteSideType				BidSide;
	///订单状态
	TShengliStockOrderStatusType		BidOrderState;
	///REM内核(硬件)处理完毕接受的时间戳，和开始发往交易所的时间戳相同
	TShengliStockTimeStampType			AcceptTimestamp;
	///交易所接受时，交易所给出的时间戳
	TShengliStockTimeStampType			ExchangeTransTimestamp;
	///REM系统收到交易所接受的时间戳
	TShengliStockTimeStampType			ExchangeAcceptTimestamp;
	///被动单/外部单标志
	TShengliStockPassiveOrderFlagType	PassiveOrderFlag;
	///系统拒绝
	TShengliStockRejectedByType			RejectedBy;
	///拒绝原因
	TShengliStockRejectReasonType		RejectReason;
	///错误原因文字
	TShengliStockRejectTextType			RejectText;
	///语法检查结果
	TShengliStockGrammerResultType		GrammarResult;
	///语法检查结果
	TShengliStockGrammerResultType		GrammarSubResult;
	///风控检查结果
	TShengliStockRiskResultType			RiskResult;
	/// 8011
	TShengliStockExchangeOrderTokenType	ExchangeOrderToken;
	/// opstation
	TShengliStockOpstationType			OpStation;
	///UserInfo
	TShengliStockUserInfoType2			UserInfo;
	///ExchangeUserinfo
	TShengliStockExchangeUserInfoType	ExchangeUserinfo;
};

///REM期权做市订单成交
struct CShengliStockQuoteOrderExecedField
{
	///消息index
	TShengliStockMsgIndexType			MsgIndex;
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户端编号
	TShengliStockClientOrderTokenType	ClOrdToken;
	///客户号
	TShengliStockClientIdType			ClientID;
	///资金账号
	TShengliStockAccountType			FundAccount;
	///申报类型
	TShengliQuoteReqType				ReqType;
	///交易所
	TShengliStockExchangeIDType			ExchID;
	///代码
	TShengliStockSymbolType				SecurityCode;
	///证券类型
	TShengliStockSecurityTypeType		SecurityType;
	///证券子类型
	TShengliStockSecurityTypeType		SecuritySubType;
	///盘后定价交易标志
	TShengliStockPfpFlagType			PfpFlag;
	///REM系统单cluster唯一编号
	TShengliStockOrderIDType			OrderID;
	///交易所单号
	TShengliStockExchangeOrderIDType	ExchangeOrderID;
	///交易所成交ID
	TShengliStockExchangeExecIDType		ExchangeExecID;
	///本次成交价
	TShengliStockOrderPriceType			LastPrice;
	///本次成交量
	TShengliStockQtyType				LastQty;
	///剩余数量
	TShengliStockQtyType				LeavesQty;
	///开平标记
	TShengliQuoteSideType				PositionSide;
	///买卖标记
	TShengliStockSideType				AskOrBid;
	///订单状态
	TShengliStockOrderStatusType		OrderState;
	///被动单/外部单标志
	TShengliStockPassiveOrderFlagType	PassiveOrderFlag;
	///REM内核(硬件)处理完毕接受的时间戳，和开始发往交易所的时间戳相同
	TShengliStockTimeStampType			AcceptTimestamp;
	///交易所接受时，交易所给出的时间戳
	TShengliStockTimeStampType			ExchangeTransTimestamp;
	///REM系统收到交易所接受的时间戳
	TShengliStockTimeStampType			ExchangeAcceptTimestamp;
	/// 8011
	TShengliStockExchangeOrderTokenType	ExchangeOrderToken;
	///UserInfo
	TShengliStockUserInfoType2			UserInfo;
	///ExchangeUserinfo
	TShengliStockExchangeUserInfoType	ExchangeUserinfo;
	///REM系统cluster唯一成交编号
	TShengliStockExecIDType_32			ExecID;
};

///REM期权做市订单撤单成功
struct CShengliStockQuoteOrderCxledField
{
	///消息index
	TShengliStockMsgIndexType			MsgIndex;
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户端编号
	TShengliStockClientOrderTokenType	ClOrdToken;
	///客户号
	TShengliStockClientIdType			ClientID;
	///资金账号
	TShengliStockAccountType			FundAccount;
	///申报类型
	TShengliQuoteReqType				ReqType;
	///交易所
	TShengliStockExchangeIDType			ExchID;
	///代码
	TShengliStockSymbolType				SecurityCode;
	///证券类型
	TShengliStockSecurityTypeType		SecurityType;
	///证券子类型
	TShengliStockSecurityTypeType		SecuritySubType;
	///盘后定价交易标志
	TShengliStockPfpFlagType			PfpFlag;
	///REM系统单cluster唯一编号
	TShengliStockOrderIDType			OrderID;
	///被撤卖单的交易所单号
	TShengliStockExchangeOrderIDType	AskExchangeOrderID;
	///被撤卖单的userid
	TShengliStockUserIDType				AskOriUserID;
	///被撤卖单的orderid
	TShengliStockOrderIDType			AskOriOrderID;
	///被撤卖单的原始客户订单编号
	TShengliStockClientOrderTokenType	AskOriClOrdToken;
	///数量
	TShengliStockQtyType				AskLeavesQty;
	///被撤买单的交易所单号
	TShengliStockExchangeOrderIDType	BidExchangeOrderID;
	///被撤买单的userid
	TShengliStockUserIDType				BidOriUserID;
	///被撤买单的orderid
	TShengliStockOrderIDType			BidOriOrderID;
	///被撤买单的原始客户订单编号
	TShengliStockClientOrderTokenType	BidOriClOrdToken;
	///数量
	TShengliStockQtyType				BidLeavesQty;
	///REM内核(硬件)处理完毕接受的时间戳，和开始发往交易所的时间戳相同
	TShengliStockTimeStampType			AcceptTimestamp;
	///交易所接受时，交易所给出的时间戳
	TShengliStockTimeStampType			ExchangeTransTimestamp;
	///REM系统收到交易所接受的时间戳
	TShengliStockTimeStampType			ExchangeAcceptTimestamp;
	///被动撤单的操作员id
	TShengliStockPassiveOptrType		PassiveOptr;
	///撤单状态
	TShengliStockCxlReqStatusType		CxlReqStatus;
	///UserInfo
	TShengliStockUserInfoType2			UserInfo;
	///ExchangeUserinfo
	TShengliStockExchangeUserInfoType	ExchangeUserinfo;
};

///REM期权做市订单撤单拒绝
struct CShengliStockQuoteOrderCxlRejectedField
{
	///消息index
	TShengliStockMsgIndexType			MsgIndex;
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户端编号
	TShengliStockClientOrderTokenType	ClOrdToken;
	///客户号
	TShengliStockClientIdType			ClientID;
	///资金账号
	TShengliStockAccountType			FundAccount;
	///申报类型
	TShengliQuoteReqType				ReqType;
	///交易所
	TShengliStockExchangeIDType			ExchID;
	///代码
	TShengliStockSymbolType				SecurityCode;
	///证券类型
	TShengliStockSecurityTypeType		SecurityType;
	///证券子类型
	TShengliStockSecurityTypeType		SecuritySubType;
	///盘后定价交易标志
	TShengliStockPfpFlagType			PfpFlag;
	///REM系统单cluster唯一编号
	TShengliStockOrderIDType			OrderID;
	///REM内核(硬件)处理完毕接受的时间戳，和开始发往交易所的时间戳相同
	TShengliStockTimeStampType			AcceptTimestamp;
	///交易所接受时，交易所给出的时间戳
	TShengliStockTimeStampType			ExchangeTransTimestamp;
	///REM系统收到交易所接受的时间戳
	TShengliStockTimeStampType			ExchangeAcceptTimestamp;
	///被动撤单的操作员id
	TShengliStockPassiveOptrType		PassiveOptr;
	///撤单状态
	TShengliStockCxlReqStatusType		CxlReqStatus;
	///系统拒绝
	TShengliStockRejectedByType			RejectedBy;
	///拒绝原因
	TShengliStockRejectReasonType		RejectReason;
	///错误原因文字
	TShengliStockRejectTextType			RejectText;
	///UserInfo
	TShengliStockUserInfoType2			UserInfo;
	///ExchangeUserinfo
	TShengliStockExchangeUserInfoType	ExchangeUserinfo;
};

////通道信息响应
struct CShengliStockCHannelField
{
	/// 请求ID
    TShengliStockRequestIDType  RequestID;
	/// 用户ID
    TShengliStockUserIDType     UserID;
	/// 客户号
	TShengliStockClientIdType   ClientID;
	///资金账号
	TShengliStockAccountType    FundAccount;
	/// 通道ID(不需要了)
    // TShengliStockChannelID   ChannelId;
	/// 会话ID
    TShengliStockSessionId      SessionId;
	/// 交易所
	TShengliStockExchangeIDType ExchID;
	/// 平台类型
    TShengliStockPlatformType   PlatformType;
	/// 申报类型
    TShengliStockOfferType 		OfferType;
	/// 平台状态
	TShengliStockPlatformState  PlatformState;
	/// 业务pbu个数
	TShengliStockBussPbuCount	BussPbuCount;
	/// 业务pbu
	TShengliStockBussPbu 		BussPbu[];
};

///下单
struct CShengliStockEnterOrderField
{
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户端编号
	TShengliStockClientOrderTokenType	ClOrdToken;
	///客户号
	TShengliStockClientIdType			ClientID;
	///证券类型
	TShengliStockSecurityTypeType		SecurityType;
	///证券子类型
	TShengliStockSecurityTypeType		SecuritySubType;	
	///资金账号
	TShengliStockAccountType			FundAccount;	
	///交易所
	TShengliStockExchangeIDType			ExchID;
	///方向
	TShengliStockSideType				Side;
	///数量
	TShengliStockQtyType				OrderQty;
	///最小成交数量
	TShengliStockQtyType				MinQty;
	///订单类型
	TShengliStockPriceTypeType			PriceType;
	///市价单时有效,最多成交价位数,0表示不限
	TShengliStockMaxPriceLevelsType		MaxPriceLevels;
	///单子的存活时间
	TShengliStockTIFType				TIF;
	///价格
	TShengliStockOrderPriceType			Price;
	///止损价
	TShengliStockOrderPriceType			StopPrice;
	///代码
	TShengliStockSymbolType				SecurityCode;
	///交易类型
	TShengliStockCashMarginFlagType		CashMarginFlag;
	///会话ID,不关心时填0即可
	TShengliStockSessionIDType			SessionID;
	///会话模式
	TShengliStockSessoinSelModeType		SessionSelMode;
	///客户使用,回报时将回传
	TShengliStockUserInfoType			UserInfo;	
	///OpStation记录ID
	TShengliStockRecordID				RecordID;
	/// 强平标记
	/**
		0:正常交易，非强平
		1~254: 强平单，同时代表强平的原因ID
	*/	
	TShengliStockForceCoverFlag			ForceCoverFlag ;
	//被硬件忽略的消息1
	TShengliStockToBypassByte			ToBypass1;
	//软件数据库落库
	TShengliStockDelegateType			DelegateType;
	//两融头寸类型
	TShengliStockBusinessType			BussType;
	//被硬件忽略的消息3
	TShengliStockToBypassByte			ToBypass3;
	//被硬件忽略的消息4
	TShengliStockToBypassByteUInt		ToBypass4;	
	// 组合单边平仓里面的组合ID(side=50时才需填写)
	TShengliStockSecondaryOrderType		SecondaryOrderID;
	///盘后定价交易标志
	TShengliStockPfpFlagType			PfpFlag;
	///南向业务中的lotsizetype
	TShengliStockLotSizeType			LotSizeType;
	///是否按合同号还款(side=21/22,25/26时才需填写)
	TShengliReturnType					ReturnType;
	///合同号(side=21/22,25/26时才需填写)
	TShengliContractNumber				ContractNumber;
	///还款金额(side=21/22,25/26时才需填写)
	TShengliStockAmountType				ReturnAmount;
	///还款数量(side=21/22,25/26时才需填写)
	TShengliStockQtyType				ReturnQty;
};

/// 订单扩展
struct CShengliStockExternOrder
{
	///可用资金
	TShengliStockAmountType				AvailBp;
	///仓位数量
	TShengliStockPosQtyType				PositonQty;
};

/// 转处置/垫券还券/待清偿扩展字段
struct CShengliStockBrokerExternOrder
{
	// 券商交易单元
	TShengliStockPBUType     BrokerPbu;
	// 券商账户
	TShengliStockAccountType BrokerAcctID;
};


///撤单
struct CShengliStockCxlOrderField
{
	///要撤订单的UserId，配合OrigClOrdToken使用。
	TShengliStockOrigUserIdType			OrigUserId;
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户端编号
	TShengliStockClientOrderTokenType	ClOrdToken;
	///客户号
	TShengliStockClientIdType			ClientID;
	///资金账号
	TShengliStockAccountType			FundAccount;
	///盛立系统产生的单子号
	TShengliStockOrderIDType            OrigOrderID;
	///要撤订单的ClOrdToken
	TShengliStockClientOrderTokenType   OrigClOrdToken;
	///单子被取消后所希望剩下的数量
	///单子取消的数量 
	TShengliStockQtyType                LeavesQty;
	///客户使用,回报时将回传
	TShengliStockUserInfoType1			UserInfo1;

	//委托方式
	TShengliStockDelegateType		DelegateType;
    //保留字段
    TShengliStockToBypassUShort		ToBypass1;
    TShengliStockToBypassByte		ToBypass2;
    TShengliStockToBypassByte		ToBypass3;
    TShengliStockToBypassByte		ToBypass4;
};

///向主席锁定/解锁标的券数量请求
struct  CShengliStockFrzUnderlyingSymbolQtyReqField
{
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户号
	TShengliStockClientIdType			ClientID;
	///资金账号
	TShengliStockAccountType			FundAccount;
	///请求ID
	TShengliStockRequestIDType			RequestID;
	///交易所ID
	TShengliStockExchangeIDType			ExchangeID;
	///市场代码
	TShengliStockSymbolType				SecurityCode;
	///锁定解锁标志
	TShengliStockFrzFlagType			FrzFlag;
	///数量
	TShengliStockQtyType				Quantity;
	///评定
	TShengliStockTextType				Remark;
	///划转类型
	TShengliPosInOutSourceType			InOutSource;
	///流水号
	TShengliSeqNo						SeqNo;
    ///交易密码
    TShengliStockTradePasswd64          Password;
};

///同主席划入划出资金请求
struct CShengliStockInOutFundAccountAmountReqField
{
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户号
	TShengliStockClientIdType			ClientID;
	///资金账号
	TShengliStockAccountType			FundAccount;
	///请求ID
	TShengliStockRequestIDType			RequestID;
	///交易所ID
	TShengliStockExchangeIDType			ExchangeID;
	///划入划出标志
	TShengliStockFrzFlagType			InOutFlag;
	///数量
	TShengliStockAmountType				Amount;
	///评定
	TShengliStockTextType				Remark;
    ///交易密码
    TShengliStockTradePasswd64          Password;
};

///向其他节点划出资金请求
struct CShengliStockTrasnBpReqField
{
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户号
	TShengliStockClientIdType			ClientID;
	///资金账号
	TShengliStockAccountType			FundAccount;
	///资金账号类型
	TShengliStockAccountTypeType		FundAccountType;
	///交易所
	TShengliStockExchangeIDType			Exchange;
	///请求ID
	TShengliStockRequestIDType			RequestID;
	///数量
	TShengliStockAmountType				Amount;
	/// 源节点
	TShengliStockNodeId					SrcNode ; 
	/// 目标节点
	TShengliStockNodeId					DstNode ; 
};

///交易所状态变化报告
struct CShengliStockExchangeStatusReportField
{
	///交易所代码
	TShengliStockExchangeIDType			ExchID;
	///交易所连接代号
	TShengliStockSessionIDType			SessionID;
	///交易所状态
	TShengliStockExchSessionSatusType	SessionStatus;

	std::string ToString()
	{
		std::stringstream str ;

		str << " ExchID:" 				<< ExchID;
		str << " SessionID:" 			<< SessionID;
		str << " SessionStatus:" 		<< SessionStatus;

		return str.str();
	}

};

///订单拒绝
struct CShengliStockOrderRejectedField
{
	///用户ID
	TShengliStockUserIDType				UserID;
	///下单时指定的ClOrdToken
	TShengliStockClientOrderTokenType	ClOrdToken;
	///REM拒绝时该值为0. 交易所拒绝时为REM系统单号
	TShengliStockOrderIDType			OrderID;
	///拒绝的时间戳
	TShengliStockTimeStampType			RejectTimeStamp;
	///系统拒绝
	TShengliStockRejectedByType			RejectedBy;
	///拒绝原因
	TShengliStockRejectReasonType		RejectReason;
	///语法检查结果
	TShengliStockGrammerResultType		GrammarResult;
	///被动标志，只有交易所拒绝的情况有可能
	TShengliStockOrderCxlPassiveFlagType PassiveFlag;
	///风控检查结果
	TShengliStockRiskResultType			RiskResult;
	///错误原因文字
	TShengliStockReasonTextType			ReasonText;

	std::string ToString()
	{
		std::stringstream str ;

		str << " UserID:" 				<< UserID;
		str << " ClOrdToken:" 			<< ClOrdToken;
		str << " OrderID:" 				<< OrderID;
		str << " RejectTimeStamp:" 		<< RejectTimeStamp;
		str << " RejectedBy:" 			<< RejectedBy;
		str << " RejectReason:" 		<< RejectReason;
		str << " GrammarResult:" 		<< GrammarResult;
		str << " PassiveFlag:" 			<< PassiveFlag;
		str << " RiskResult:" 			<< RiskResult;
		str << " ReasonText:" 			<< ReasonText;

		return str.str();
	}

};

///撤单拒绝
struct CShengliStockOrderCxlRejectedField
{
	///用户ID
	TShengliStockUserIDType				UserID;
	///订单凭证
	TShengliStockClientOrderTokenType	ClOrdToken;
	///单号
	TShengliStockOrderIDType            OrderID;
	///REM系统拒绝的时间戳，或者如果是交易所拒绝，REM处理交易所拒绝的时间戳
	TShengliStockTimeStampType          RejectTimeStamp;
	///如果是交易所撤单拒绝，交易所消息中提供的时间戳。
	TShengliStockTimeStampType			ExchangeTransTimestamp;
	///系统拒绝
	TShengliStockRejectedByType			RejectedBy;
	///拒绝原因
	TShengliStockRejectReasonType		RejectReason;
	///语法检查
	TShengliStockGrammerResultType		GrammarResult;
	///被动撤单标志
	TShengliStockOrderCxlPassiveFlagType PassiveFlag;
	///风控检查结果
	TShengliStockRiskResultType			RiskResult;
	///错误原因文字
	TShengliStockCxlRejectReasonTextType ReasonText;
	///被撤订单的UserID，找不到原单的场景时填0
	TShengliStockUserIDType				OrigUserID;
	///被撤订单的ClOrdToken，找不到原单的场景时填0
	TShengliStockClientOrderTokenType	OrigClOrdToken;

	std::string ToString()
	{
		std::stringstream str ;

		str << " UserID:" 				<< UserID;
		str << " ClOrdToken:" 			<< ClOrdToken;
		str << " OrderID:" 				<< OrderID;
		str << " RejectTimeStamp:" 		<< RejectTimeStamp;
		str << " ExchangeTransTimestamp:"<< ExchangeTransTimestamp;
		str << " RejectedBy:" 			<< RejectedBy;
		str << " RejectReason:" 			<< RejectReason;
		str << " GrammarResult:" 		<< GrammarResult;
		str << " PassiveFlag:" 			<< PassiveFlag;
		str << " RiskResult:" 			<< RiskResult;
		str << " ReasonText:" 			<< ReasonText;
		str << " OrigUserID:" 			<< OrigUserID;
		str << " OrigClOrdToken:" 		<< OrigClOrdToken;
		return str.str();
	}

};

/// ETF申购赎回成交回报
/// Head
typedef CShengliStockOrderExecedField CShengliStockEtfExecHeadField;
/// Body
struct  CShengliStockEtfExecBodyField
{
	///成份股证券代码
	TShengliStockSymbolType				MemberSecurityCode;
	///股份交付数量
	TShengliStockQtyType				DeliveryQty;
	///交易所
	TShengliStockExchangeIDType			MemberExchID;
	///现金替代比例
	TShengliStockSubstCashRateType		SubstCashRate;
};

///向主席锁定/解锁标的券数量请求响应
struct  CShengliStockFrzUnderlyingSymbolQtyField
{
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户号
	TShengliStockClientIdType			ClientID;
	///资金账号
	TShengliStockAccountType			FundAccount;
	///交易所ID
	TShengliStockExchangeIDType			ExchangeID;
	///请求ID
	TShengliStockRequestIDType			RequestID;
	///市场编码
	TShengliStockSymbolType				SecurityCode;
	///锁定解锁标志
	TShengliStockFrzFlagType			FrzFlag;
	///数量
	TShengliStockQtyType				Quantity;
	///结果标号
	TShengliStockResultType				Result;
	///结果内容
	TShengliStockTextType				MsgText;
};

///同主席划入划出资金请求响应
struct CShengliStockInOutFundAccountAmountField
{
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户号
	TShengliStockClientIdType			ClientID;
	///资金账户
	TShengliStockAccountType			FundAccount;
	///请求ID
	TShengliStockRequestIDType			RequestID;
	///划入划出标志
	TShengliStockFrzFlagType			RrzFlag;
	///数量
	TShengliStockAmountType				Amount;
	///结果标号
	TShengliStockResultType				Result;
	///消息内容
	TShengliStockTextType				MsgText;
};

///向交易节点划转资金请求响应
struct CShengliStockTrasnBpField
{
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户号
	TShengliStockClientIdType			ClientID;
	///资金账号
	TShengliStockAccountType			FundAccount;
	///资金账号类型
	TShengliStockAccountTypeType		FundAccountType;
	///交易所
	TShengliStockExchangeIDType			Exchange;
	///请求ID
	TShengliStockRequestIDType			RequestID;
	///数量
	TShengliStockAmountType				Amount;
	///结果标号
	TShengliStockResultType				Result;
	///消息内容
	TShengliStockTextType				MsgText;
	/// 源节点
	TShengliStockNodeId					SrcNode ; 
	/// 目标节点
	TShengliStockNodeId					DstNode ; 
};

///系统信息上报
struct CShengliSystemMsgReportField
{
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户号
	TShengliStockClientIdType			ClientID;
	///资金账号
	TShengliStockAccountType			FundAccount;
	///消息类型
	int									MsgType;
	///消息码
	int									MsgCode;
	///消息内容
	TShengliStockTextType				MsgText;
};

struct CShengliOpStationReportReq
{
	///用户key
	TShengliOpStaionCustomerKey			CustomerKey;
	///上报内容
	TShengliOpStationReportContent		OpStationContent;
};

struct CShengliOpStationReportResp
{
	///用户key
	TShengliOpStaionCustomerKey			CustomerKey;
	///上报结果
	TShengliOpStationReportResult		Result;
	///OpStationID
	TShengliOpStationID					OpStationID;
	///用户ID
	TShengliUserID						UserID;
};

///客户号资金状态查询请求
struct CShengliStockReqQueryBpStatusField
{
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户号
	TShengliStockClientIdType			ClientID;
	///节点信息(非必填, 不填的话, 查询连接节点)
	TShengliTradeNode					Node;
};

///查询出入金
struct CShengliStockQueryCashInOutField
{
	///用户ID
	TShengliStockUserIDType			UserID;
	///客户号
	TShengliStockClientIdType		ClientID;
	///资金账号
	TShengliStockAccountType		FundAccount;
};

///查询出入金的返回
struct CShengliStockRespCashInOutField
{
	///用户ID
	TShengliStockUserIDType				  UserID;
	///客户号
	TShengliStockClientIdType			  ClientID;
	///资金账号
	TShengliStockAccountType			  FundAccount;
	///资金账号类型
	TShengliStockAccountTypeType		  FundAccountType;
	///出入金源
	TShengliBpInOutSourceType			  InOutSource;
	///出入金标识
	TShengliBpInOutFlagType				  CashInOutFlag;
	///业务资金(实际返回金额是放大1w倍的)
	TShengliStockCashInOutAmountType	  ModifyBp;
	///上报时间
	TShengliStockCashInOutTimeType		  UpDt;
	///流水序号
    TShengliSeqNo                         SeqNo;
	///查询结果
	TShengliStockCashInOutQueryResultType Result;
	///结果内容
	TShengliStockTextType			      MsgText;
	///节点 
	TShengliStockNodeId					  Node;
	///业务序号
	TShengliSeqNo						  BusinessSno;	
	///业务类型
	TShengliStockBpBusinessType			  BusinessType;	
	///执行状态
	TShengliStockExecuteState			  ExecuteState;	
	///失败原因
	TShengliStockTextType				  FailedText;
};

/// 证券划拨记录查询
struct CShengliStockQueryTransferPositionField
{
	///用户ID
	TShengliStockUserIDType			UserID;
	///客户号
	TShengliStockClientIdType		ClientID;
	///资金账号
	TShengliStockAccountType		FundAccount;
};

/// 证券划拨记录查询
struct CShengliStockRespTransferPositionField
{	
	///流水序号
    TShengliSeqNo                       SeqNo;
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户号
	TShengliStockClientIdType			ClientID;
	///资金账号
	TShengliStockAccountType			FundAccount;
	///资金账号类型
	TShengliStockAccountTypeType		FundAccountType;
	///仓位划拨源
	TShengliPosInOutSourceType			InOutSource;
	///仓位划拨标志
	TShengliPosInOutFlagType			InOutFlag;
	///交易所  填空
	TShengliStockExchangeIDType			ExchID;
	///代码  填空
	TShengliStockSymbolType				SecurityCode;
	/// 股东账户
	TShengliStockAccountType			TradeAccount;	
	///PBU
	TShengliPBU							TradePosPbu;
	// 今仓，昨仓标记
	TShengliStockPosDayType				OvnOrToday ; 	///< 昨仓，今仓	
	// 调整数量 
	TShengliStockQtyType				PosDeltaQty ; 
	///上报时间
	TShengliStockCashInOutTimeType		UpDt;
	///状态
	TShengliOperatorCheckFlagType		State;
	///评定
	TShengliStockTextType				Remark;
} ;

/// 查询风控阈值  请求结构体
struct CShengliStockReqQueryRiskThresholdValueField
{
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户号
	TShengliStockClientIdType			ClientID;
	///资金账号
	TShengliStockAccountType			FundAccount;
	/// 风控ID号
	TShengliRiskRuleID					RiskRuleID;
	///证券类型  填空
	TShengliStockSecurityTypeType		SecurityType;
	///证券子类型  填空
	TShengliStockSecurityTypeType		SecuritySubType;
	///交易所  填空
	TShengliStockExchangeIDType			ExchID;
	///代码  填空
	TShengliStockSymbolType				SecurityCode;
};

/// 查询风控阈值  返回结构体
struct CShengliStockReqQueryRiskThresholdValueRespField
{
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户号
	TShengliStockClientIdType			ClientID;
	///资金账号
	TShengliStockAccountType			FundAccount;
	///风控ID号
	TShengliRiskRuleID					RiskRuleID;
	///风控类型
	TShengliRiskRuleType				RiskRuleType;	
	///证券类型
	TShengliStockSecurityTypeType		SecurityType;
	///证券子类型 
	TShengliStockSecurityTypeType		SecuritySubType;
	///交易所
	TShengliStockExchangeIDType			ExchID;
	///代码
	TShengliStockSymbolType				SecurityCode;	
	///参数个数	最大为3 
	TShengliRiskRuleParamCount			ParamCount;	
	///门限值 
	TShengliRiskValue					RiskThreholdValue[3];
	///查询结果
	TShengliQueryResult					Result;
	///开关
	TShengliStockSwitchType				Switch;
	/// 节点 
	TShengliStockNodeId					NodeId;
};

/// 查询风控统计值 头部消息
struct CShengliStockReqQueryHeaderField
{
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户号
	TShengliStockClientIdType			ClientID;
	///资金账号
	TShengliStockAccountType			FundAccount;
	/// 查询个数  指向 CShengliStockReqQueryRiskValueField 的个数 
	TShengliRiskRuleParamCount			QryRiskCount;
};

/// 查询 风控统计值 结构体
struct CShengliStockReqQueryRiskValueField
{
	/// 风控ID号
	TShengliRiskRuleID					RiskRuleID;
	///证券类型  填空
	TShengliStockSecurityTypeType		SecurityType;
	///证券子类型  填空
	TShengliStockSecurityTypeType		SecuritySubType;
	///交易所  填空
	TShengliStockExchangeIDType			ExchID;
	///代码  填空
	TShengliStockSymbolType				SecurityCode;
};


/// 查询风控统计值   返回结构体
struct CShengliStockReqQueryRiskValueRespField
{
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户号
	TShengliStockClientIdType			ClientID;
	///资金账号
	TShengliStockAccountType			FundAccount;
	///风控ID号
	TShengliRiskRuleID					RiskRuleID;
	///风控类型
	TShengliRiskRuleType				RiskRuleType;
	///证券类型
	TShengliStockSecurityTypeType		SecurityType;
	///证券子类型 
	TShengliStockSecurityTypeType		SecuritySubType;
	///交易所
	TShengliStockExchangeIDType			ExchID;
	///代码
	TShengliStockSymbolType				SecurityCode;
	///门限值 
	TShengliRiskValue					RiskValue;
	///查询结果
	TShengliQueryResult					Result;
	///更新时间
	TShengliRiskValueUpdTimeType		UpdTime;
	///开关
	TShengliStockSwitchType				Switch;	
	/// 节点 
	TShengliStockNodeId					NodeId;
	///风险度参数对应的可用资金
	TShengliRiskValue					RiskAvailbleBp;
	///风险度参数对应保证金
	TShengliRiskValue					RiskMargin;
};

///查询账户旁路风控当前值
struct CShengliStockReqQueryAcctMonitorValueField
{
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户号
	TShengliStockClientIdType			ClientID;
	///资金账号
	TShengliStockAccountType			FundAccount;
};

///查询账户旁路风控 返回结构体
struct CShengliStockReqQueryAcctMonitorValueRespField
{
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户号
	TShengliStockClientIdType			ClientID;
	///资金账号
	TShengliStockAccountType			FundAccount;
	///账户监控ID号
	TShengliAcctMonitorID				AcctMoniotrID;
	///交易所
	TShengliStockExchangeIDType			ExchID;
	///监控条目
	TShengliStockResultText				MonitorEntryDisp;
	///监控备注
	TShengliStockTextType				Memo;
	///实时值 
	TShengliRiskValue					CurrentValue;
	///预警线1
	TShengliRiskValue					Precaution1;
	///查询结果
	TShengliQueryResult					Result;
	///更新时间
	TShengliRiskValueUpdTimeType		UpdTime;
	///标的
	TShengliStockSymbolType				Symbol;
	/// 节点 
	TShengliStockNodeId					NodeId;
	/// 分子当前值
	TShengliRiskValue					MoleculeValue;
	/// 分母当前值
	TShengliRiskValue					DenominatorValue;
	/// 启用条件当前值
	TShengliRiskValue					ConditionValue;
};

///报价下单
struct CShengliQuoteEnterOrderField
{
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户端编号
	TShengliStockClientOrderTokenType	ClOrdToken;
	///客户号
	TShengliStockClientIdType			ClientID;
	///证券类型
	TShengliStockSecurityTypeType		SecurityType;
	///证券子类型
	TShengliStockSecurityTypeType		SecuritySubType;
	///资金账号
	TShengliStockAccountType			FundAccount;
	///交易所
	TShengliStockExchangeIDType			ExchID;
	///方向
	TShengliStockSideType				Side;
	///代码
	TShengliStockSymbolType				SecurityCode;
	///申报类型
 	TShengliQuoteReqType				ReqType;
	///报价类型
	TShengliQuoteType					QuoteType;
	///买价
	TShengliStockOrderPriceType			BidPx;
	///买数量
	TShengliStockQtyType				BidQty;
	///买方向
	TShengliQuoteSideType				BidSide;
	///卖价
	TShengliStockOrderPriceType			AskPx;
	///卖数量
	TShengliStockQtyType				AskQty;
	///卖方向
	TShengliQuoteSideType				AskSide;
	///询价请求编号(回应报价的时候，要填,其它填空串)
	TShengliQuoteReqID					QuoteReqID;
	///供客户使用，柜台回报时将回传
	TShengliStockUserInfoType2			UserInfo;
	///供客户使用，深交所交易所回报时将回传
	TShengliStockExchangeUserInfoType	ExchangeUserInfo;
	///委托方式
	TShengliStockDelegateType			DelegateType;
	///OpStation记录ID
	TShengliStockRecordID				RecordID;
    ///会话ID,不关心时填0即可
    TShengliStockSessionIDType          SessionID;
    ///会话模式
    TShengliStockSessoinSelModeType     SessionSelMode;
};

///交易所询价
struct CShengliExchangeInqueryField
{
	///报价PBU
	TShengliQuotePBU					ReportPbu;
	///提交PBU
	TShengliQuotePBU					SubmitPbu;
	///交易所
	TShengliStockExchangeIDType			Exchange;
	///代码
	TShengliStockSymbolType				SecurityCode;
	///所有者类型
	TShengliRemOwnerType				OwnerType;
	///交易转发时间
	TShengliStockTimeStampType			TransactTime;
	///市场单号
	TShengliMarketOrderID				MarketOrderID;
	///执行单号
	TShengliExecID						ExecID;
	///客户订单编号
	TShengliClOrdID						ClOrdID;
	///证券账户
	TShengliExchangeAccount				ExchangeAccount;
	///询价请求编号
	TShengliQuoteReqID					QuoteReqID;
	///询价请求事务类型
	TShengliQuoteRequestTransType		QuoteRequestTransType;
	///询价请求类型
	TShengliQuoteRequestType			QuoteRequestType;
	///询价请求状态
	TShengliQuoteRequestStatus			QuoteRequestStatus;
	///私有报价
	TShengliPrivateQuote				PrivateQuote;
	///数量
	TShengliStockQtyType				OrderQty;
	///价格
	TShengliStockOrderPriceType			Price;
	///方向
	TShengliStockSideType				Side;
	///询价请求失效时间	
	TShengliStockTimeStampType			ExpireTime;
	///报价类型
	TShengliQuoteType					QuoteType;
	///报价价格类型，预留
	TShengliQuotePriceType				QuotePriceType;
	///备注
	TShengliMemo						Memo;
};

/// 中继登录请求
struct CShengliStockProxySubmitDataField
{
	/// AppID
	TShengliStockAppIDType				AppID;//终端客户的APPID
	/// AuthCode
	TShengliStockAuthCodeType			AuthCode;//终端客户的AppId对应的AuthCode
	/// 客户终端公网IP
	TShengliStockIP						TerminalPubNetIP;
	/// 客户终端公网端口号
	TShegliStockPort					TerminalPubNetPort;
	/// 客户终端登入时间
	TShengliStockLoginTimeType			TerminalLoginTime;
	/// 异常标识
	TShengliStockExceptionFlagType		ExceptionFlag;
	/// RealyID 必须是本次连接的登录请求中一致的APPidRelayId,不强制填写
	TShengliStockAppIDType				RelayID;
	/// 终端采集信息密文
	TShengliStockLocalSystemInfoType	TerminalSystemInfo; 
	///终端客户使用的资金账号
	TShengliStockAccountType			FundAccount ;//	可选，不填时，使用中继登录用户绑定的首个资金账号
};

/// 中继提交客户采集信息的返回结构
struct CShengliStockRspInfoField
{
	/// 错误码
	int									MsgCode;
	/// 错误内容
	TShengliStockTextType				MsgText;
};

//订阅请求
struct CShengliStockSubscribeField
{
	TShengliUserID						UserID;
};

//订阅回复
struct CShengliStockRespSubscribeField
{
	TShengliUserID						UserID;
	TShengliStockErrNoType				ErrCode;
	TShengliStockErrText				ErrText;
};

//推送交易所订单单号
struct CShengliStockRespMktCltOrdIDField
{
	TShengliUserID						UserID;
	TShengliStockClientIdType			ClientID;
	TShengliStockAccountType			FundAccount;
	TShengliStockOrderType				OrderType;
	TShengliStockClientOrderTokenType	CltOrderToken;
	TShengliUserID						OperUserID;
	TShengliStockOrderIDType			OrderID;
	TShengliUserID						OrigUserID;
	TShengliStockClientOrderTokenType	OrigCltOrderToken;
	TShengliStockOrderIDType			OrigOrderID;
	TShengliMktCltOrdID					MarketCltOrderID;
};

///报价单回滚请求
struct CShengliStockQuoteRewindReqField
{
	/// 用户ID
	TShengliStockUserIDType				UserID;
	/// 客户号
	TShengliStockClientIdType			ClientID;
	/// 要开始同步的消息序号
	TShengliStockMsgIndexType			NextMsgIndex;
};

///报价单回滚完成
struct CShengliStockQuoteOrderRewindFinishField
{
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户号
	TShengliStockClientIdType			ClientID;
	///错误码
	TShengliStockErrorCodeType			ErrCode;
};

///查询合约保证金信息
struct CShengliStockQuerySymbolMarginInfoReqField
{
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户号
	TShengliStockClientIdType			ClientID;
	///交易所
	TShengliStockExchangeIDType			ExchID;
	///资金账号
	TShengliStockAccountType			FundAccount;
	///合约信息
    TShengliStockSymbolType 			SecurityCode;
};

///查询合约保证金回复信息
struct CShengliStockQuerySymbolMarginInfoRespField
{
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户号
	TShengliStockClientIdType			ClientID;
    ///交易所
    TShengliStockExchangeIDType			ExchID;
	///资金账号
	TShengliStockAccountType			FundAccount;
	///合约信息
    TShengliStockSymbolType 			SecurityCode;
    ///开仓保证金
    TShengliStockAmountType				OpenMarin;
    ///交易所保证金
    TShengliStockAmountType				ExchangeMarin;
    ///风险保证金
    TShengliStockAmountType				RiskMargin;
    ///结果标号
    TShengliStockQueryResultType        Result;
};

///查询合约费用信息
struct CShengliStockQuerySymbolFeeInfoReqField
{
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户号
	TShengliStockClientIdType			ClientID;
	///交易所
	TShengliStockExchangeIDType			ExchID;
	///资金账号
	TShengliStockAccountType			FundAccount;
	///合约信息
    TShengliStockSymbolType 			SecurityCode;
};

struct TShengFeeConfigInfo
{
    ///按金额收取比例
    TShengliRate       						m_FeeAmount; 
	///每手收取的金额
    TShengliStockAmountType					m_FeeQty;
	///费用最小值
    TShengliStockAmountType					m_FeeMin;
	///费用最大值 ，只有交易所有效    
    TShengliStockAmountType					m_FeeMax;
	///费用类型
	TShengliStockRemFeeType					m_FeeType ;

};

///查询合约费用回复信息
struct CShengliStockQuerySymbolFeeInfoRespField
{
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户号
	TShengliStockClientIdType			ClientID;
    ///交易所
    TShengliStockExchangeIDType			ExchID;
	///资金账号
	TShengliStockAccountType			FundAccount;
	///合约信息
    TShengliStockSymbolType 			SecurityCode;
	///合约类型
	TShengliStockSecurityTypeType		SecurityType;
	///合约子类型
    TShengliStockSecuritySubTypeType    SecuritySubType;
    ///side
	TShengliStockSideType 				Side;
	///配置个数
	TShengliFeeConfigCount				ValidCount;
	///结果标号
    TShengliStockQueryResultType        Result;
	///手续费配置信息
	TShengFeeConfigInfo					FeeConfig[FEE_CONFIG_MAX_COUNT];
};

///查询签约银行信息
struct CShengliStockQuerySigningBankInfoReqField
{
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户号
	TShengliStockClientIdType			ClientID;
    ///交易所(非必填)
    TShengliStockExchangeIDType			ExchID;
	///资金账号
	TShengliStockAccountType			FundAccount;
	///币种
	TShengliCurrencyType				Currency;
	///渠道(非必填)
	TShengliChannelType					Channel;
	//银衍业务标识
	TShengliCubsbTrdIDType				CubsbTrdID;
};

///查询签约银行回复信息
struct CShengliStockQuerySigningBankInfoRespField
{
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户号
	TShengliStockClientIdType			ClientID;
    ///交易所
    TShengliStockExchangeIDType			ExchID;
	///资金账号
	TShengliStockAccountType			FundAccount;
	///币种
	TShengliCurrencyType				Currency;
	///银行代码
	TShengliExtOrgType					ExtOrg;
	///银行名称
	TShengliExtOrgNameType				ExtOrgName;
	///结果标号
    TShengliQueryBankInfoResultType     Result;
	///消息
	TShengliStockTextType				MsgText;
	///是否校验账户密码
	TShengliCheckPasswdType			    CheckFundPasswd; 
	///是否校验银行密码
	TShengliCheckPasswdType			    CheckBankPasswd; 
};

///查询银行余额
struct CShengliStockQueryBankBalanceInfoReqField
{
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户号
	TShengliStockClientIdType			ClientID;
    ///交易所(非必填)
    TShengliStockExchangeIDType			ExchID;
	///资金账号
	TShengliStockAccountType			FundAccount;
	///币种
	TShengliCurrencyType				Currency;
	///银行代码
	TShengliExtOrgType					ExtOrg;
	///渠道(非必填)
	TShengliChannelType					Channel;
    //资金账户密码(非必填)
    TShengliPwdType						AcctPwd;
	//银行密码(非必填)
	TShengliPwdType						BankPwd;
};

///查询银行余额回复消息
struct CShengliStockQueryBankBalanceInfoRespField
{
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户号
	TShengliStockClientIdType			ClientID;
    ///交易所
    TShengliStockExchangeIDType			ExchID;
	///资金账号
	TShengliStockAccountType			FundAccount;
	///币种
	TShengliCurrencyType				Currency;
	///银行代码
	TShengliExtOrgType					ExtOrg;
	///机构代码
	TShengliOrgCodeType					OrgCode;
	///资金余额
	TShengliStockAmountType				FundBln;
	///结果标号
    TShengliQueryBankInfoResultType     Result;
	///消息
	TShengliStockTextType				MsgText;
};

///一步式入金
struct CShengliStockOneStepTransferInCashReqField
{
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户号
	TShengliStockClientIdType			ClientID;
    ///交易所(非必填)
    TShengliStockExchangeIDType			ExchID;
	///资金账号
	TShengliStockAccountType			FundAccount;
	///币种
	TShengliCurrencyType				Currency;
	///银行代码
	TShengliExtOrgType					ExtOrg;
	///转账金额
	TShengliStockAmountType				TransAmt;
	///渠道(非必填)
	TShengliChannelType					Channel;
    //资金账户密码(非必填)
    TShengliPwdType						AcctPwd;
	//银行密码(非必填)
	TShengliPwdType						BankPwd;
};

///一步式入金回复消息
struct CShengliStockOneStepTransferInCashRespField
{
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户号
	TShengliStockClientIdType			ClientID;
    ///交易所
    TShengliStockExchangeIDType			ExchID;
	///资金账号
	TShengliStockAccountType			FundAccount;
	///币种
	TShengliCurrencyType				Currency;
	///银行代码
	TShengliExtOrgType					ExtOrg;
	///转账金额
	TShengliStockAmountType				TransAmt;
	///结果标号
    TShengliOneStepTransferResultType   Result;
    ///消息
	TShengliStockTextType				MsgText;

};

///一步式出金
struct CShengliStockOneStepTransferOutCashReqField
{
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户号
	TShengliStockClientIdType			ClientID;
    ///交易所(非必填)
    TShengliStockExchangeIDType			ExchID;
	///资金账号
	TShengliStockAccountType			FundAccount;
	///币种
	TShengliCurrencyType				Currency;
	///银行代码
	TShengliExtOrgType					ExtOrg;
	///转账金额
	TShengliStockAmountType				TransAmt;
    ///渠道(非必填)
    TShengliChannelType					Channel;
	//资金账户密码(非必填)
	TShengliPwdType						AcctPwd;
	//银行密码(非必填)
	TShengliPwdType						BankPwd;
};

///一步式出金回复消息
struct CShengliStockOneStepTransferOutCashRespField
{
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户号
	TShengliStockClientIdType			ClientID;
    ///交易所
    TShengliStockExchangeIDType			ExchID;
	///资金账号
	TShengliStockAccountType			FundAccount;
	///币种
	TShengliCurrencyType				Currency;
	///银行代码
	TShengliExtOrgType					ExtOrg;
	///转账金额
	TShengliStockAmountType				TransAmt;
	///结果标号
    TShengliOneStepTransferResultType   Result;
	///消息
	TShengliStockTextType				MsgText;
};

///银行冲正(没有使用)
struct CShengliStockBankReversalReqField
{

};

///银行冲正回复消息(没有使用)
struct CShengliStockBankReversalRespField
{

};

///异常处理(没有使用)
struct CShengliStockBankTransferExceptionHandlingReqField
{

};

///异常处理(没有使用)
struct CShengliStockBankTransferExceptionHandlingRespField
{

};


// 客户端 类型
struct CShengliStockTradeClientTypeReqField
{
	TShengliStockUserIDType				UserID;  	///<  用户ID
	TShengliStockClientProdInfoType     ProcInfo ;  ///< 产品类型
} ;

// 查询 支持的委托方式
struct CShengliStockQueryDelegateTypeReqField
{
	TShengliStockUserIDType				UserID;  	///<  用户ID
} ;

// 查询 支持的委托方式
struct CShengliStockQueryDeletageTypeRespField
{
	TShengliStockUserIDType				UserID;  	///<  用户ID
	TShengliStockDelegateType			DelegateType; ///< 委托方式
	TShengliStockTextType				DelegateDesc ; ///< 委托方描述	
	TShengliStockDelegateVer			DelegateVer; ///< 委托类型
} ;


// 查询资金账户划拨策略
struct CShengliStockQueryFundStrategyCfg
{
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户号
	TShengliStockClientIdType			ClientID;
	///资金账号
	TShengliStockAccountType			FundAccount;
} ;

struct TShengliStockQueryFundStrategyCfgItem
{
	/// 营业部 
	TShengliStockBranchIdType			BranchID ;
	/// 交易所
	TShengliStockExchangeIDType			ExchangeID ;
	/// 预警线类型
	TShengliStockFundType				CordonType ;
	/// 预警线
	T_PRICE_4 							CordonValue ;
	/// 维护线类型
	TShengliStockFundType				MaintainType ;
	/// 维持线
	T_PRICE_4							MaintainValue ;
	/// 持续时间
	TShengliStockSecond					DurationTime ;
	/// 熔断时间
	TShengliStockSecond					FusingTime ;
	/// T日预警线类型
	TShengliStockFundType				T_CordonType ;
	/// T日预警线
	T_PRICE_4 							T_CordonValue ;
	/// T日维护线类型
	TShengliStockFundType				T_MaintainType ;
	/// T日维持线
	T_PRICE_4							T_MaintainValue ;
	/// T日持续时间
	TShengliStockSecond					T_DurationTime ;
	/// T日熔断时间
	TShengliStockSecond					T_FusingTime ;
};

// 自动划拨策略配置信息回报
struct CShengliStockQueryFundStrategyCfgResp
{
	///用户ID
	TShengliStockUserIDType					UserID;
	///客户号
	TShengliStockClientIdType				ClientID;
	///股东账户
	TShengliStockTradeAccountType			TradeAccount ;	
	///资金账号
	TShengliStockAccountType			 	FundAccount ;	
	///查询资金划拨配置项
	TShengliStockQueryFundStrategyCfgItem 	TransfStrategyCfgItem[TShengliStockTransfStrategyItemCount];
    ///结果标号
    TShengliStockTransfStrategyCfgResultType   Result;
	///资金划拨节点信息
	TShengliStockNodeId						TransfStrategyCfgNodeItem[TShengliStockTransfStrategyItemCount];
} ;

// 自动划拨策略对应交易所的值
struct TShengliStockSetFundStrategyCfgItem
{
	/// 交易所
	TShengliStockExchangeIDType			ExchangeID ;
	/// 预警线类型
	TShengliStockFundType				CordonType ;
	/// 预警线
	T_PRICE_4 							CordonValue ;
	/// 维护线类型
	TShengliStockFundType				MaintainType ;
	/// 维持线
	T_PRICE_4							MaintainValue ;
	/// 持续时间
	TShengliStockSecond					DurationTime ;
	/// 熔断时间
	TShengliStockSecond					FusingTime ;
};

// 设置自动划拨策略的值
struct CShengliStockSetFundStrategyCfg
{
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户号
	TShengliStockClientIdType			ClientID;
	///资金账号
	TShengliStockAccountType			FundAccount ;	
	/// 策略类型
	TShengliStockTransfStrategyType		TransfStrategyType ;
	/// 自动划拨策略对应交易所的值
	TShengliStockSetFundStrategyCfgItem TransfStrategyCfgItem[TShengliStockTransfStrategyItemCount];
} ;

// 设置自动划拨策略的值
struct CShengliStockSetFundStrategyCfgResp
{
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户号
	TShengliStockClientIdType			ClientID;
	///资金账号
	TShengliStockAccountType			FundAccount ;	
	/// 策略类型
	TShengliStockTransfStrategyType		TransfStrategyType ;
	/// 自动划拨策略对应交易所的值
	TShengliStockSetFundStrategyCfgItem TransfStrategyCfgItem[TShengliStockTransfStrategyItemCount];
	///结果标号
    TShengliStockTransfStrategyCfgResultType   Result;
} ;

// 查询自动划拨策略状态
struct CShengliStockQueryFundStrategySwitchStatus
{
	///用户ID
	TShengliStockUserIDType						UserID;
	///客户号
	TShengliStockClientIdType					ClientID;
	///资金账号
	TShengliStockAccountType					FundAccount;
} ;


// 查询自动划拨策略状态回复
struct CShengliStockQueryFundStrategySwitchStatusResp
{
	///用户ID
	TShengliStockUserIDType						UserID;
	///客户号
	TShengliStockClientIdType					ClientID;
	///资金账号
	TShengliStockAccountType					FundAccount;	
	///结果标号
    TShengliStockTransfStrategyCfgResultType   	Result;
	/// 设置策略开关状态
	TShengliStockTransfStrategySwitchStatus     SwitchStatus ;
} ;

// 设置自动划拨策略状态
struct CShengliStockSetFundStrategySwitchStatus
{
	///用户ID
	TShengliStockUserIDType				        UserID;
	///客户号
	TShengliStockClientIdType			        ClientID;
	///资金账号
	TShengliStockAccountType			        FundAccount;
	/// 设置策略开关状态
	TShengliStockTransfStrategySwitchStatus		SwitchStatus ;
} ;

// 设置自动划拨策略状态回复
struct CShengliStockSetFundStrategySwitchStatusResp
{
	///用户ID
	TShengliStockUserIDType						UserID;
	///客户号
	TShengliStockClientIdType					ClientID;
	///资金账号
	TShengliStockAccountType					FundAccount;
	/// 设置策略开关状态
	TShengliStockTransfStrategySwitchStatus		SwitchStatus ;
	///结果标号
    TShengliStockTransfStrategyCfgResultType    Result;
} ;

/// 查询委托请求
struct CShengliStockReqQueryEntrustField
{
	///请求序号
	TShengliStockRequestIDType		 RequestID;
	///用户ID
	TShengliStockUserIDType			UserID;
	///客户号
	TShengliStockClientIdType		ClientID;
	///资金账号
	TShengliStockAccountType		FundAccount;
	///查询源
	TShengliQueryFlag				QryFlag;
	///委托编码ID
	TShengliStockEntrustIDType		OrderID;
	///客户端编号
	TShengliStockClientOrderTokenType	ClOrdToken;
	///市场
	TShengliStockExchangeIDType		ExchID;
	///证券代码
	TShengliStockSymbolType			SecurityCode;
	///委托方向
	TShengliStockSideType			Side;
	///订单状态数量
	TShengliStockRequestNumType		StateNum;
	///订单状态
	TShengliStockOrderStateType		OrderState[16];
	//起始序号
	TShengliSeqNumber64				StartIdx;
	///本次查询最大返回数量(最大单次查询上限为10000)
	TShengliStockRequestNumType     RequestNum;
};

/// 查询委托响应
struct CShengliStockRespQueryEntrustField
{
	///请求序号
	TShengliStockRequestIDType				RequestID;
	///用户ID
	TShengliStockUserIDType					UserID;
	///当前序号
	TShengliSeqNumber32						CurIdx;
	/// 当前记录在服务器中游标 
	TShengliStockCursorMarkType				CurCursorMark;
	///委托用户ID
	TShengliStockUserIDType					Entrust_UserID;
	///客户号
	TShengliStockClientIdType				ClientID;
	///资金账号
	TShengliStockAccountType				FundAccount;
	///客户端编号
	TShengliStockClientOrderTokenType		ClOrdToken;
	///REM系统单cluster唯一编号，撤单标识原始订单号OrigOrderID
	TShengliStockOrderIDType				OrderID;
	///交易所单号
	TShengliStockExchangeOrderIDType		ExchangeOrderID;
	///面向交易所的ordertoken
	TShengliStockExchangeOrderTokenType		ExchangeOrderToken;
	///市场
	TShengliStockExchangeIDType				ExchID;
	///代码
	TShengliStockSymbolType					SecurityCode;
	///证券类型
	TShengliStockSecurityTypeType			SecurityType;
	///证券子类型
	TShengliStockSecuritySubTypeType		SecuritySubType;
	///方向
	TShengliStockSideType					Side;
	///订单类型
	TShengliStockPriceTypeType				PriceType;
	///数量
	TShengliStockQtyType					OrderQty;
	///最小成交数量
	TShengliStockQtyType					MinQty;
	///市价单时有效,最多成交价位数,0表示不限
	TShengliStockMaxPriceLevelsType			MaxPriceLevels;
	///单子的存活时间
	TShengliStockTIFType					TIF;
	///会话ID
	TShengliStockSessionIDType				SessionID;
	///价格
	TShengliStockOrderPriceType				Price;
	///止损价
	TShengliStockOrderPriceType				StopPrice;
	///交易类型
	TShengliStockCashMarginFlagType			CashMarginFlag;
	///会话模式
	TShengliStockSessoinSelModeType			SessionSelMode;
	///交易所接受标志
	TShengliStockExchangeAcceptFlagType		ExchangeAcceptFlag;
	///总成交量
	TShengliStockQtyType					FilledQty;
	///订单状态
	TShengliStockOrderStatusType			OrderState;
	///被动单/外部单标志
	TShengliStockPassiveOrderFlagType		PassiveOrderFlag;
	///只要不为0，就是强平的原因
	TShengliStockForceCoverFlag				ForceCoverFlag; 
	///收到订单的时间，单位为纳秒
	TShengliStockTimeStampType				RecvTimestamp;
	///REM内核(硬件)处理完毕接受的时间戳，和开始发往交易所的时间戳相同&REM接受撤单请求并发往交易所的时间戳
	TShengliStockTimeStampType				AcceptTimestamp;
	///REM系统收到交易所接受的时间戳
	TShengliStockTimeStampType				ExchangeAcceptTimestamp;
	///交易所提供的撤单时间戳，交易所接受时，交易所给出的时间戳
	TShengliStockTimeStampType				ExchangeTransTimestamp;
	//交易所营业部
	TShengliStockBranchIdType				BranchID;
	///下单时候的UserInfo，UserInfo1为opstationID，UserInfo2为用户的自定义数据
	TShengliStockUserInfo1Type				UserInfo1;
	TShengliStockUserInfoType				UserInfo2;
	///委托方式
	TShengliStockDelegateType				DelegateType;
	///撤单状态
	TShengliStockMarketCxlReqStatusType		CxlReqStatus;
	///订单特有
	///--期权扩展字段--///
	///期权合约过期日
	TShengliStockTradingDateType			ExpireDate;
	///交易所
	TShengliStockExchangeIDType				UnderlyingExchID;
	///期权标的证券代码
	TShengliStockSymbolType					UnderlyingSecurityCode;
	///期权合约账户代码
	TShengliStockContractAccountCodeType	ContractAccountCode;
	///期权合约代码
	TShengliStockContractIDType				ContractID;
	///期权看涨看跌
	TShengliStockCallOrPutType				CallOrPut;
	///期权行权价
	TShengliStockOrderPriceType				StrikePrice;
	///报价单特有
	///申报类型
	TShengliQuoteReqType					QuoteReqType;
	///卖边价格	
	TShengliStockOrderPriceType				AskPrice;
	///卖边数量	
	TShengliStockQtyType					AskQty;
	///卖边方向	
	TShengliQuoteSideType					AskSide;
	///卖边订单状态	
	TShengliStockOrderStatusType			AskOrderState;
	///卖边总成交量
	TShengliStockQtyType					AskFilledQty;
	///买边价格	
	TShengliStockOrderPriceType				BidPrice;
	///买边数量	
	TShengliStockQtyType					BidQty;
	///买边方向	
	TShengliQuoteSideType					BidSide;
	///买边订单状态	
	TShengliStockOrderStatusType			BidOrderState;
	///买边总成交量
	TShengliStockQtyType					BidFilledQty;
	///UserInfo
	TShengliStockUserInfoType2				UserInfo3;
	///ExchangeUserinfo
	TShengliStockExchangeUserInfoType		ExchangeUserinfo;
	// 多腿信息	
	CShengliStockExternCombOrder			Extern;	// 扩展信息
	CShengliStockCombLegField				Leg[4];	// 多腿信息，最多4腿

	///< 证券名称
	TShengliStockSymbolNameType				SecurityName;		
	///成交均价
	TShengliStockOrderPriceType				ExecPrice;	
	///成交数量
	TShengliStockQtyType					ExecQty;
	///拒绝原因
	TShengliStockRejectReasonType			RejectReason;
	///委托序号
	TShengliStockEntrstNO					EntrstNo;
	///查询结果
    TShengliStockQueryResultType    		Result;
};

/// 查询委托成交请求
struct CShengliStockReqQueryEntrustExecutionField
{
	///请求序号
	TShengliStockRequestIDType		 	RequestID;
	///用户ID
	TShengliStockUserIDType				UserID;
	///客户号
	TShengliStockClientIdType			ClientID;
	///资金账号
	TShengliStockAccountType			FundAccount;
	///查询源
	TShengliQueryFlag					QryFlag;
	///预留字段(原是 填写交易所成交ID的)	
	char								Reservered[4];
	///委托编码ID
	TShengliStockEntrustIDType			OrderID;
	///客户端编号
	TShengliStockClientOrderTokenType	ClOrdToken;
	///市场
	TShengliStockExchangeIDType			ExchID;
	///证券代码
	TShengliStockSymbolType				SecurityCode;
	///委托方向
	TShengliStockSideType				Side;
	//起始序号
	TShengliSeqNumber64					StartIdx;
	///本次查询最大返回数量(最大单次查询上限为10000)
	TShengliStockRequestNumType      	RequestNum;
	///交易所成交ID
	TShengliStockExchangeExecIDType		ExchangeExecID;
};

/// 查询委托成交响应
struct CShengliStockRespQueryEntrustExecutionField
{
	///请求序号
	TShengliStockRequestIDType				RequestID;
	///用户ID
	TShengliStockUserIDType					UserID;
	///当前序号
	TShengliSeqNumber32						CurIdx;
	/// 当前记录在服务器中游标 
	TShengliStockCursorMarkType				CurCursorMark;
	///委托用户ID
	TShengliStockUserIDType					Entrust_UserID;
	///客户号
	TShengliStockClientIdType				ClientID;
	///资金账号
	TShengliStockAccountType				FundAccount;
	///客户端编号
	TShengliStockClientOrderTokenType		ClOrdToken;
	///REM系统单cluster唯一编号，撤单标识原始订单号OrigOrderID
	TShengliStockOrderIDType				OrderID;
	///交易所单号
	TShengliStockExchangeOrderIDType		ExchangeOrderID;
	///面向交易所的ordertoken
	TShengliStockExchangeOrderTokenType		ExchangeOrderToken;
	///市场
	TShengliStockExchangeIDType				ExchID;
	///代码
	TShengliStockSymbolType					SecurityCode;
	///证券类型
	TShengliStockSecurityTypeType			SecurityType;
	///证券子类型
	TShengliStockSecuritySubTypeType		SecuritySubType;
	///方向
	TShengliStockSideType					Side;
	///被动单/外部单标志
	TShengliStockPassiveOrderFlagType		PassiveOrderFlag;
	///本次成交价
	TShengliStockOrderPriceType				LastPrice;
	///本次成交量	
	TShengliStockQtyType					LastQty;
	///剩余数量	
	TShengliStockQtyType					LeavesQty;
	///开平标记	
	TShengliQuoteSideType					PositionSide;
	///买卖标记	
	TShengliStockSideType					AskOrBid;
	///订单状态	
	TShengliStockOrderStatusType			OrderState;
	///REM系统cluster唯一成交编号	
	TShengliStockExecIDType_32				ExecID;
	///交易所成交ID	
	TShengliStockExchangeExecIDType			ExchangeExecID;
	///交易所接受时，交易所给出的时间戳	
	TShengliStockTimeStampType				ExchangeTransTimestamp;
	///UserInfo
	TShengliStockUserInfoType2				UserInfo3;
	///ExchangeUserinfo
	TShengliStockExchangeUserInfoType		ExchangeUserinfo;

	///证券账户
	TShengliExchangeAccount					ExchangeAccount;
	///期权合约代码
	TShengliStockContractIDType				ContractID;
	///期权标的证券代码
	TShengliStockSymbolType					UnderlyingSecurityCode;
	///订单类型
	TShengliStockPriceTypeType				PriceType;
	///最小成交数量
	TShengliStockQtyType					MinQty;
	///市价单时有效,最多成交价位数,0表示不限
	TShengliStockMaxPriceLevelsType			MaxPriceLevels;
	///单子的存活时间
	TShengliStockTIFType					TIF;
	///委托序号
	TShengliStockEntrstNO					EntrstNo;
	///证券名称
	TShengliStockSymbolNameType				SecurityName;		
	///查询结果
    TShengliStockQueryResultType    		Result;
};

/// 15:00闭市消息推送
struct CShengliStockCallAuctionEndMsg
{
	///闭市状态
	TShengliStockCallAuctionEndFlag 		CallAuctionEndFlag;
	/// 非交易闭市状态
	TShengliStockCallAuctionEndFlag			NonTradingEndFlag ; 
};

/// 查询节点
struct CShengliStockReqQueryNodeField
{
	///资金账号
	TShengliStockAccountType		FundAccount;
} ;

/// 节点消息体
struct CShengliStockNodeField
{
	///客户号
	TShengliStockClientIdType	 ClientID ;
	///资金账号
	TShengliStockAccountType	 FundAccount ;
	// 节点标记
	TShengliStockNodeFlag		 CurrentNode ;	
	// 节点ID
	TShengliStockNodeId			 NodeId  ;	
	// 节点名称
	TShengliStockNodeName		 NodeName ;	
} ;

#pragma pack(pop)

#endif
