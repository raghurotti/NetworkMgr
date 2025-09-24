#ifndef __C_COMMONAPI_SERVER_NetworkAPI_JDD_H
#define __C_COMMONAPI_SERVER_NetworkAPI_JDD_H
#include <string.h>
#include <thread>
#include "C_COMMONAPI_SERVER_jddFrameAPI_GEN.h"
#include <mutex>
#include<vector>

//using namespace v1::NetworkManager;
using namespace v1::JDDFrame;
class C_CONTROLLER_IMP;

class C_COMMONAPI_SERVER_NetworkAPI_JDD: public nre::C_COMMONAPI_SERVER_jddFrameAPI_GEN {

	public:

	typedef enum
	{
		NTW_RX_JDAFrame,
		NTW_RX_JDDFrameMFCM_Mx1,
		NTW_RX_JDDFrameMFCM_Mx2,
		NTW_RX_JDDFrameDCDC_Mx1,
		NTW_RX_JDDFrameDCDC_Mx2,
		NTW_RX_JDDFrameVCU_Mx1,
		NTW_RX_JDDFrameVCU_Mx2,
		NTW_RX_JDDFrameMCU_Mx1,
		NTW_RX_JDDFrameMCU_Mx2,
		NTW_RX_JDDFrameESP_Mx1,
		NTW_RX_JDDFrameESP_Mx2,
		NTW_RX_JDDFrameTBMU_Mx1,
		NTW_RX_JDDFrameTBMU_Mx2,
		NTW_RX_JDDFrameAVAS_Mx1,
		NTW_RX_JDDFrameAVAS_Mx2,
		NTW_RX_JDDFrameECM_Mx1,
		NTW_RX_JDDFrameECM_Mx2,
		NTW_RX_JDDFrameTCU_Mx1,
		NTW_RX_JDDFrameTCU_Mx2,
		NTW_RX_JDDFrameEPS_Mx1,
		NTW_RX_JDDFrameEPS_Mx2,
		NTW_RX_JDDFrameLVNSD_Mx1,
		NTW_RX_JDDFrameLVNSD_Mx2,
		NTW_RX_JDDAFrameGSM_Mx1,
		NTW_RX_JDDAFrameGSM_Mx2,
		NTW_RX_JDDFramePLU_Mx1,
		NTW_RX_JDDFramePLU_Mx2,
		NTW_RX_JDDFramePEPS_Mx1,
		NTW_RX_JDDFramePEPS_Mx2,
		NTW_RX_JDA_JDD_MSG_NUMBER
	}NTW_RXMSG_Key;

		C_COMMONAPI_SERVER_NetworkAPI_JDD(C_CONTROLLER_IMP* p_ctrl);
		virtual ~C_COMMONAPI_SERVER_NetworkAPI_JDD();
		void init(void);
		void notifyJDDReceived(::v1::JDDFrame::jddFrameAPI::JDD_Frame payload);
		void evaluate_Receive_Frame(jddFrameAPI::JDD_RxFrame_Identifier _pSignalKey, std::vector< uint8_t > &pData, uint8_t &pDataSize, jddFrameAPI::JDD_FrameStatus &pStatus);
		virtual void JDD_Register_Callback(const std::shared_ptr<CommonAPI::ClientId> _client, std::vector< jddFrameAPI::JDD_RxFrame_Key > _pSignalKeys, JDD_Register_CallbackReply_t _reply) override;
		virtual void JDD_UnRegister_Callback(const std::shared_ptr<CommonAPI::ClientId> _client, std::vector< jddFrameAPI::JDD_RxFrame_Key > _pSignalKeys, JDD_UnRegister_CallbackReply_t _reply) override;
		virtual void JDD_Receive_Frame(const std::shared_ptr<CommonAPI::ClientId> _client, jddFrameAPI::JDD_RxFrame_Identifier _Identifier, JDD_Receive_FrameReply_t _reply) override;
		jddFrameAPI::JDD_RxFrame_Identifier MCU_To_TCU_JDD_Signal_Mapping(NTW_RXMSG_Key mcu_key);


		


	private:
		C_CONTROLLER_IMP* m_ctrl;   

};
#endif


