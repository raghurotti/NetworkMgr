#ifndef C_COMMONAPI_CLIENT_IMP_JDD_H_
#define C_COMMONAPI_CLIENT_IMP_JDD_H_

#include "C_COMMONAPI_CLIENT_GEN.h"
#include <string>
#include "C_RXSignals_JDD.h"


class C_CONTROLLER_IMP;
class C_COMMONAPI_SERVER_NetworkAPI_JDD;

class C_COMMONAPI_CLIENT_IMP_JDD: public nre::C_COMMONAPI_CLIENT_GEN 
{
	public:
		C_COMMONAPI_CLIENT_IMP_JDD(C_CONTROLLER_IMP* p_ctrl);
		~C_COMMONAPI_CLIENT_IMP_JDD();
        void Init(C_COMMONAPI_SERVER_NetworkAPI_JDD *p_commonApiServer);
    
		void SOC_LIFECYCLE_ProxyAvailable() override;
		void onJDDFrameReceived(const ::iMicro::iMicroStructs::JDD_Frame_t& jddFrame);
		void handleJDDNWSync();		
		
	private:
		C_CONTROLLER_IMP* m_ctrl; 
		C_COMMONAPI_SERVER_NetworkAPI_JDD* commonApiServer = nullptr;
		std::mutex m_table_jddMutex;
		C_RX_Signals_JDD m_jddObj;
};
#endif