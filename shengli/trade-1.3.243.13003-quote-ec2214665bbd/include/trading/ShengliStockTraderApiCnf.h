/*!
* \file  ShengliStockTraderApi.h
* \brief 交易和查询客户端公共的头文件
*
* 此文件描述了使用交易客户端所需类型和函数的定义
*
* \author  SHENGLI
* \version 1.0
* \date    2014-04-18
*/

#pragma  once 
#include "ShengliStockTraderApi.h"

class SL_TRADE_CLASS CShengliStockTraderApiCnf : public CShengliStockTraderApi 
{
public:	
	virtual ~CShengliStockTraderApiCnf(){ }

	// 加载配置
	virtual int LoadConfig( const char * p_file_name="./sl_api_config.xml") = 0;

	///用户登录 修改成 Start
	virtual int StartTrade( CShengliStockReqUserLoginNewField* pLogin, unsigned int nRequestID) = 0;
	
	/// 获取自定义配置	
	/// 如果不存在，那么返回空指针(NULL) ;
	virtual const char* GetCustomConfig(const char *p_custom_conf_name ) = 0 ;

	// 客户需要记录的日志
	virtual void WriteLog(const char * p_log ) = 0 ; 

protected :
	///初始化
	virtual int Init() = 0 ;

	///注册前置机网络地址
	///@param pszFrontAddress：前置机网络地址。
	///@remark 网络地址的格式为：“protocol://ipaddress:port”，如：”tcp://127.0.0.1:17001”。 
	///@remark “tcp”代表传输协议，“127.0.0.1”代表服务器地址。”17001”代表服务器端口号。
    virtual int RegisterFront(char *pszTradeAddress, char *pscQueryAddress)  = 0;
	virtual int RegisterFront(const char* TradeIP, unsigned short TradePort, const char* QueryIP, unsigned short QueryPort)  = 0;
    virtual int RegisterFront(CShengliStockAddrConfigField* pConfig) = 0;
	
	///清理已注册的前置机网络地址
    virtual void ClearRegisteredFront() = 0;

	///初始化socket线程模型，需要再Init之前调用。
	virtual void InitSocketThreadMode(CShengliStockConnConfigField* pConfig)  = 0;	
};


SL_TRADE_FUN CShengliStockTraderApiCnf* CreateShengliOptTraderApiCnf(); 

