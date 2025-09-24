#include "C_COMMONAPI_CLIENT_IMP_JDD.h"
#include <C_CONTROLLER_IMP.h>
#include <thread>
#include <mutex>




C_COMMONAPI_CLIENT_IMP_JDD::C_COMMONAPI_CLIENT_IMP_JDD(
	C_CONTROLLER_IMP* p_ctrl) 
{
}

C_COMMONAPI_CLIENT_IMP_JDD::~C_COMMONAPI_CLIENT_IMP_JDD() 
{
}


void C_COMMONAPI_CLIENT_IMP_JDD::Init(C_COMMONAPI_SERVER_NetworkAPI_JDD* p_commonApiServer) 
{
	ClassLog(DLT_LOG_INFO) << "C_COMMONAPI_CLIENT_IMP_JDD Init" << C_DLT_LOG::endl;
	commonApiServer = p_commonApiServer;
	m_jddObj.Init_RX_Signals_JDD_Table();
	InitInterface();
}

void C_COMMONAPI_CLIENT_IMP_JDD::SOC_LIFECYCLE_ProxyAvailable()
{
	getSOC_LIFECYCLEProxy()->getJDD_FrameAttribute().getChangedEvent().subscribe(
			[this](const ::iMicro::iMicroStructs::JDD_Frame_t& jddFrame)
			{this->onJDDFrameReceived(jddFrame);}
			);
	ClassLog(DLT_LOG_INFO) << "SOC_LIFECYCLE_ProxyAvailable" << C_DLT_LOG::endl;			
}

void C_COMMONAPI_CLIENT_IMP_JDD::handleJDDNWSync()
{
	std::lock_guard<std::mutex> guard(m_table_jddMutex);
	C_RX_Signals_JDD::m_table_Jdd.clear();
	m_jddObj.Init_RX_Signals_JDD_Table();
}


void C_COMMONAPI_CLIENT_IMP_JDD::onJDDFrameReceived(const ::iMicro::iMicroStructs::JDD_Frame_t& jddFrame) 
{     
	::v1::JDDFrame::jddFrameAPI::JDD_Frame jdd_frame;   
    std::vector<uint8_t> vec_jddFrame = jddFrame.getPayload();
	ClassLog(DLT_LOG_VERBOSE) << "onJDDFrameReceived MCU FrameNo: " << jddFrame.getFrameNum() << C_DLT_LOG::endl;

	std::lock_guard<std::mutex> guard(m_table_jddMutex);
	if (jddFrame.getFrameNum() < C_RX_Signals_JDD::m_table_Jdd.size())
	{
		C_RX_Signals_JDD::m_table_Jdd[commonApiServer->MCU_To_TCU_JDD_Signal_Mapping(static_cast<C_COMMONAPI_SERVER_NetworkAPI_JDD::NTW_RXMSG_Key>(jddFrame.getFrameNum()))].data.clear();
		C_RX_Signals_JDD::m_table_Jdd[commonApiServer->MCU_To_TCU_JDD_Signal_Mapping(static_cast<C_COMMONAPI_SERVER_NetworkAPI_JDD::NTW_RXMSG_Key>(jddFrame.getFrameNum()))].valid = C_RX_Signals_JDD::NTW_Status::NTW_OK;
		C_RX_Signals_JDD::m_table_Jdd[commonApiServer->MCU_To_TCU_JDD_Signal_Mapping(static_cast<C_COMMONAPI_SERVER_NetworkAPI_JDD::NTW_RXMSG_Key>(jddFrame.getFrameNum()))].data = vec_jddFrame;
	}
	else
	{
		ClassLog(DLT_LOG_INFO) << "onJDDFrameReceived :Invalid dataNo " << jddFrame.getFrameNum() << C_DLT_LOG::endl;
		return;
	}
	ClassLog(DLT_LOG_INFO) << "onJDDFrameReceived TCU FrameNo: " << commonApiServer->MCU_To_TCU_JDD_Signal_Mapping(static_cast<C_COMMONAPI_SERVER_NetworkAPI_JDD::NTW_RXMSG_Key>(jddFrame.getFrameNum())) << C_DLT_LOG::endl;
	/*for(unsigned i=0 ;i < C_RX_Signals_JDD::m_table_Jdd[commonApiServer->MCU_To_TCU_JDD_Signal_Mapping(static_cast<C_COMMONAPI_SERVER_NetworkAPI_JDD::NTW_RXMSG_Key>(jddFrame.getFrameNum()))].data.size(); i++ )
	{
		ClassLog(DLT_LOG_INFO) << "onJDDFrameReceived payload: " << C_RX_Signals_JDD::m_table_Jdd[commonApiServer->MCU_To_TCU_JDD_Signal_Mapping(static_cast<C_COMMONAPI_SERVER_NetworkAPI_JDD::NTW_RXMSG_Key>(jddFrame.getFrameNum()))].data[i] << C_DLT_LOG::endl;
	}*/
	jdd_frame.setData(vec_jddFrame);
	jdd_frame.setPJddKey(commonApiServer->MCU_To_TCU_JDD_Signal_Mapping(static_cast<C_COMMONAPI_SERVER_NetworkAPI_JDD::NTW_RXMSG_Key>(jddFrame.getFrameNum())));
	jdd_frame.setDataSize(vec_jddFrame.size());
	
	commonApiServer->notifyJDDReceived(jdd_frame);
}
