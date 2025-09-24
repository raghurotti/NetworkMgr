#include "C_CONTROLLER_IMP.h"
#include "C_COMMONAPI_SERVER_NetworkAPI_JDD.h"

using namespace nre;

C_COMMONAPI_SERVER_NetworkAPI_JDD::C_COMMONAPI_SERVER_NetworkAPI_JDD(
	C_CONTROLLER_IMP *p_ctrl) : C_COMMONAPI_SERVER_jddFrameAPI_GEN(), m_ctrl(p_ctrl)
{
}

C_COMMONAPI_SERVER_NetworkAPI_JDD::~C_COMMONAPI_SERVER_NetworkAPI_JDD()
{
}

void C_COMMONAPI_SERVER_NetworkAPI_JDD::init(void)
{
	ClassLog(DLT_LOG_INFO) << "C_COMMONAPI_SERVER_NetworkAPI_JDD :init " << C_DLT_LOG::endl;
	InitInterface();
}

void C_COMMONAPI_SERVER_NetworkAPI_JDD::JDD_Register_Callback(const std::shared_ptr<CommonAPI::ClientId> _client, std::vector<jddFrameAPI::JDD_RxFrame_Key> _pSignalKeys, JDD_Register_CallbackReply_t _reply)
{
	ClassLog(DLT_LOG_INFO) << "JDD_Register_Callback " << C_DLT_LOG::endl;
	(void)_client;
	for (jddFrameAPI::JDD_RxFrame_Key lKey : _pSignalKeys)
	{
		if (lKey >= 0 && lKey <= jddFrameAPI::JDD_RxFrame_Key::Literal::JDDFramePEPS)
		{
			//ClassLog(DLT_LOG_INFO) << __PRETTY_FUNCTION__ << " JDD Key : " << (int)lKey << C_DLT_LOG::endl;
			switch (lKey)
			{
			case jddFrameAPI::JDD_RxFrame_Key::Literal::JDAFrame:
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JOURNAL_ALERTES].enabled = 1;
				break;
			case jddFrameAPI::JDD_RxFrame_Key::Literal::JDDFrameMFCM:
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_CMF_0].enabled = 1;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_CMF_1].enabled = 1;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_CMF_2].enabled = 1;
				break;
			case jddFrameAPI::JDD_RxFrame_Key::Literal::JDDFrameDCDC:
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_OBC_0].enabled = 1;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_OBC_1].enabled = 1;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_OBC_2].enabled = 1;
				break;
			case jddFrameAPI::JDD_RxFrame_Key::Literal::JDDFrameVCU:
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_VCU_0].enabled = 1;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_VCU_1].enabled = 1;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_VCU_2].enabled = 1;
				break;
			case jddFrameAPI::JDD_RxFrame_Key::Literal::JDDFrameMCU:
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_MCU_0].enabled = 1;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_MCU_1].enabled = 1;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_MCU_2].enabled = 1;
				break;
			case jddFrameAPI::JDD_RxFrame_Key::Literal::JDDFrameESP:
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_UC_0].enabled = 1;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_UC_1].enabled = 1;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_UC_2].enabled = 1;
				break;
			case jddFrameAPI::JDD_RxFrame_Key::Literal::JDDFrameTBMU:
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_TBMU_0].enabled = 1;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_TBMU_1].enabled = 1;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_TBMU_2].enabled = 1;
				break;
			case jddFrameAPI::JDD_RxFrame_Key::Literal::JDDAFrameGSM:
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_ESM_0].enabled = 1;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_ESM_1].enabled = 1;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_ESM_2].enabled = 1;
				break;
			case jddFrameAPI::JDD_RxFrame_Key::Literal::JDDFrameAVAS:
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_AVAS_0].enabled = 1;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_AVAS_1].enabled = 1;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_AVAS_2].enabled = 1;
				break;
			case jddFrameAPI::JDD_RxFrame_Key::Literal::JDDFrameECM:
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_CMM_0].enabled = 1;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_CMM_1].enabled = 1;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_CMM_2].enabled = 1;
				break;
			case jddFrameAPI::JDD_RxFrame_Key::Literal::JDDFrameTCU:
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_BV_0].enabled = 1;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_BV_1].enabled = 1;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_BV_2].enabled = 1;
				break;
			case jddFrameAPI::JDD_RxFrame_Key::Literal::JDDFrameEPS:
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_DIRA_0].enabled = 1;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_DIRA_1].enabled = 1;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_DIRA_2].enabled = 1;
				break;
			case jddFrameAPI::JDD_RxFrame_Key::Literal::JDDFrameLVNSD:
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_LVNSD_0].enabled = 1;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_LVNSD_1].enabled = 1;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_LVNSD_2].enabled = 1;
				break;
			case jddFrameAPI::JDD_RxFrame_Key::Literal::JDDFramePLU:
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_PLUS_0].enabled = 1;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_PLUS_1].enabled = 1;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_PLUS_2].enabled = 1;
				break;
			case jddFrameAPI::JDD_RxFrame_Key::Literal::JDDFramePEPS:
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_PEPS_0].enabled = 1;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_PEPS_1].enabled = 1;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_PEPS_2].enabled = 1;
				break;
			default:
				ClassLog(DLT_LOG_INFO) << __PRETTY_FUNCTION__ << " INVALID JDD FRAME" << C_DLT_LOG::endl;
				break;
			}
		}
	}
	_reply();
}

void C_COMMONAPI_SERVER_NetworkAPI_JDD::JDD_UnRegister_Callback(const std::shared_ptr<CommonAPI::ClientId> _client, std::vector<jddFrameAPI::JDD_RxFrame_Key> _pSignalKeys, JDD_UnRegister_CallbackReply_t _reply)
{
	ClassLog(DLT_LOG_INFO) << "JDD_UnRegister_Callback " << C_DLT_LOG::endl;
	(void)_client;
	for (jddFrameAPI::JDD_RxFrame_Key lKey : _pSignalKeys)
	{
		if (lKey >= 0 && lKey <= jddFrameAPI::JDD_RxFrame_Key::Literal::JDDFramePEPS)
		{
			//ClassLog(DLT_LOG_INFO) << __PRETTY_FUNCTION__ << " JDD Key : " << (int)lKey << C_DLT_LOG::endl;
			switch (lKey)
			{
			case jddFrameAPI::JDD_RxFrame_Key::Literal::JDAFrame:
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JOURNAL_ALERTES].enabled = 0;
				break;
			case jddFrameAPI::JDD_RxFrame_Key::Literal::JDDFrameMFCM:
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_CMF_0].enabled = 0;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_CMF_1].enabled = 0;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_CMF_2].enabled = 0;
				break;
			case jddFrameAPI::JDD_RxFrame_Key::Literal::JDDFrameDCDC:
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_OBC_0].enabled = 0;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_OBC_1].enabled = 0;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_OBC_2].enabled = 0;
				break;
			case jddFrameAPI::JDD_RxFrame_Key::Literal::JDDFrameVCU:
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_VCU_0].enabled = 0;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_VCU_1].enabled = 0;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_VCU_2].enabled = 0;
				break;
			case jddFrameAPI::JDD_RxFrame_Key::Literal::JDDFrameMCU:
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_MCU_0].enabled = 0;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_MCU_1].enabled = 0;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_MCU_2].enabled = 0;
				break;
			case jddFrameAPI::JDD_RxFrame_Key::Literal::JDDFrameESP:
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_UC_0].enabled = 0;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_UC_1].enabled = 0;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_UC_2].enabled = 0;
				break;
			case jddFrameAPI::JDD_RxFrame_Key::Literal::JDDFrameTBMU:
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_TBMU_0].enabled = 0;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_TBMU_1].enabled = 0;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_TBMU_2].enabled = 0;
				break;
			case jddFrameAPI::JDD_RxFrame_Key::Literal::JDDAFrameGSM:
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_ESM_0].enabled = 0;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_ESM_1].enabled = 0;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_ESM_2].enabled = 0;
				break;
			case jddFrameAPI::JDD_RxFrame_Key::Literal::JDDFrameAVAS:
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_AVAS_0].enabled = 0;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_AVAS_1].enabled = 0;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_AVAS_2].enabled = 0;
				break;
			case jddFrameAPI::JDD_RxFrame_Key::Literal::JDDFrameECM:
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_CMM_0].enabled = 0;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_CMM_1].enabled = 0;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_CMM_2].enabled = 0;
				break;
			case jddFrameAPI::JDD_RxFrame_Key::Literal::JDDFrameTCU:
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_BV_0].enabled = 0;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_BV_1].enabled = 0;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_BV_2].enabled = 0;
				break;
			case jddFrameAPI::JDD_RxFrame_Key::Literal::JDDFrameEPS:
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_DIRA_0].enabled = 0;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_DIRA_1].enabled = 0;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_DIRA_2].enabled = 0;
				break;
			case jddFrameAPI::JDD_RxFrame_Key::Literal::JDDFrameLVNSD:
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_LVNSD_0].enabled = 0;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_LVNSD_1].enabled = 0;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_LVNSD_2].enabled = 0;
				break;
			case jddFrameAPI::JDD_RxFrame_Key::Literal::JDDFramePLU:
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_PLUS_0].enabled = 0;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_PLUS_1].enabled = 0;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_PLUS_2].enabled = 0;
				break;
			case jddFrameAPI::JDD_RxFrame_Key::Literal::JDDFramePEPS:
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_PEPS_0].enabled = 0;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_PEPS_1].enabled = 0;
				C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_PEPS_2].enabled = 0;
				break;
			default:
				ClassLog(DLT_LOG_INFO) << __PRETTY_FUNCTION__ << " INVALID JDD FRAME" << C_DLT_LOG::endl;
				break;
			}
		}
	}
	_reply();
}

void C_COMMONAPI_SERVER_NetworkAPI_JDD::notifyJDDReceived(::v1::JDDFrame::jddFrameAPI::JDD_Frame payload)
{

	switch (payload.getPJddKey())
	{
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JOURNAL_ALERTES:
	{
		if (C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JOURNAL_ALERTES].enabled)
		{
			this->fireJDA_NOTIFICATION_JDAFrameEvent(payload);
		}
		break;
	}
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_CMF_0:
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_CMF_1:
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_CMF_2:
	{
		if ((C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_CMF_0].enabled) ||
			(C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_CMF_1].enabled) ||
			(C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_CMF_2].enabled))
		{
			this->fireJDA_NOTIFICATION_JDDFrameMFCMEvent(payload);
		}
		break;
	}
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_OBC_0:
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_OBC_1:
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_OBC_2:
	{
		if ((C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_OBC_0].enabled) ||
			(C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_OBC_1].enabled) ||
			(C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_OBC_2].enabled))
		{
			this->fireJDA_NOTIFICATION_JDDFrameDCDCEvent(payload);
		}
		break;
	}
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_VCU_0:
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_VCU_1:
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_VCU_2:
	{
		if ((C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_VCU_0].enabled) ||
			(C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_VCU_1].enabled) ||
			(C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_VCU_2].enabled))
		{
			this->fireJDA_NOTIFICATION_JDDFrameVCUEvent(payload);
		}
		break;
	}
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_MCU_0:
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_MCU_1:
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_MCU_2:
	{
		if ((C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_MCU_0].enabled) ||
			(C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_MCU_1].enabled) ||
			(C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_MCU_2].enabled))
		{
			this->fireJDA_NOTIFICATION_JDDFrameMCUEvent(payload);
		}
		break;
	}
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_UC_0:
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_UC_1:
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_UC_2:
	{
		if ((C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_UC_0].enabled) ||
			(C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_UC_1].enabled) ||
			(C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_UC_2].enabled))
		{
			this->fireJDA_NOTIFICATION_JDDFrameESPEvent(payload);
		}
		break;
	}
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_TBMU_0:
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_TBMU_1:
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_TBMU_2:
	{
		if ((C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_TBMU_0].enabled) ||
			(C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_TBMU_1].enabled) ||
			(C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_TBMU_2].enabled))
		{
			this->fireJDA_NOTIFICATION_JDDFrameTBMUEvent(payload);
		}
		break;
	}
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_ESM_0:
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_ESM_1:
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_ESM_2:
	{
		if ((C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_ESM_0].enabled) ||
			(C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_ESM_1].enabled) ||
			(C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_ESM_2].enabled))
		{
			this->fireJDA_NOTIFICATION_JDDAFrameGSMEvent(payload);
		}
		break;
	}
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_AVAS_0:
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_AVAS_1:
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_AVAS_2:
	{
		if ((C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_AVAS_0].enabled) ||
			(C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_AVAS_1].enabled) ||
			(C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_AVAS_2].enabled))
		{
			this->fireJDA_NOTIFICATION_JDDFrameAVASEvent(payload);
		}
		break;
	}
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_CMM_0:
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_CMM_1:
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_CMM_2:
	{
		if ((C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_CMM_0].enabled) ||
			(C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_CMM_1].enabled) ||
			(C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_CMM_2].enabled))
		{
			this->fireJDA_NOTIFICATION_JDDFrameECMEvent(payload);
		}
		break;
	}
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_BV_0:
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_BV_1:
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_BV_2:
	{
		if ((C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_BV_0].enabled) ||
			(C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_BV_1].enabled) ||
			(C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_BV_2].enabled))
		{
			this->fireJDA_NOTIFICATION_JDDFrameTCUEvent(payload);
		}
		break;
	}
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_DIRA_0:
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_DIRA_1:
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_DIRA_2:
	{
		if ((C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_DIRA_0].enabled) ||
			(C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_DIRA_1].enabled) ||
			(C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_DIRA_2].enabled))
		{
			this->fireJDA_NOTIFICATION_JDDFrameEPSEvent(payload);
		}
		break;
	}
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_LVNSD_0:
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_LVNSD_1:
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_LVNSD_2:
	{
		if ((C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_LVNSD_0].enabled) ||
			(C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_LVNSD_1].enabled) ||
			(C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_LVNSD_2].enabled))
		{
			this->fireJDA_NOTIFICATION_JDDFrameLVNSDEvent(payload);
		}
		break;
	}
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_PLUS_0:
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_PLUS_1:
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_PLUS_2:
	{
		if ((C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_PLUS_0].enabled) ||
			(C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_PLUS_1].enabled) ||
			(C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_PLUS_2].enabled))
		{
			this->fireJDA_NOTIFICATION_JDDFramePLUEvent(payload);
		}
		break;
	}
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_PEPS_0:
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_PEPS_1:
	case jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_PEPS_2:
	{
		if ((C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_PEPS_0].enabled) ||
			(C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_PEPS_1].enabled) ||
			(C_RX_Signals_JDD::m_table_Jdd[jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_PEPS_2].enabled))
		{
			this->fireJDA_NOTIFICATION_JDDFramePEPSEvent(payload);
		}
		break;
	}
	default:
		ClassLog(DLT_LOG_INFO) << __PRETTY_FUNCTION__ << " INVALID JDD FRAME ON notifyJDDReceived" << C_DLT_LOG::endl;
		break;
	}
}

void C_COMMONAPI_SERVER_NetworkAPI_JDD::evaluate_Receive_Frame(jddFrameAPI::JDD_RxFrame_Identifier _pSignalKey, std::vector<uint8_t> &pData, uint8_t &pDataSize, jddFrameAPI::JDD_FrameStatus &pStatus)
{
	ClassLog(DLT_LOG_INFO) << "evaluate_Receive_Frame , received frame key " << _pSignalKey << C_DLT_LOG::endl;
	if (_pSignalKey <= jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_PEPS_2)
	{
		pData = C_RX_Signals_JDD::m_table_Jdd[_pSignalKey].data;
		pDataSize = pData.size();
		pStatus = static_cast<jddFrameAPI::JDD_FrameStatus::Literal>(C_RX_Signals_JDD::m_table_Jdd[_pSignalKey].valid);
	}
	else
	{
		ClassLog(DLT_LOG_INFO) << "Invalid JDD Signal" << C_DLT_LOG::endl;
	}

	/*for (unsigned i = 0; i < pData.size(); i++)
	{
		ClassLog(DLT_LOG_INFO) << "JDD_Receive_Frame : JDD Frame Data" << pData[i] << C_DLT_LOG::endl;
	}*/
}

void C_COMMONAPI_SERVER_NetworkAPI_JDD::JDD_Receive_Frame(const std::shared_ptr<CommonAPI::ClientId> _client, jddFrameAPI::JDD_RxFrame_Identifier _Identifier, JDD_Receive_FrameReply_t _reply)
{
	ClassLog(DLT_LOG_INFO) << "JDD_Receive_Frame " << C_DLT_LOG::endl;
	(void)_client;
	std::vector<uint8_t> pData = {};
	uint8_t pDataSize = 0u;
	jddFrameAPI::JDD_FrameStatus pStatus = jddFrameAPI::JDD_FrameStatus::JDD_Frame_Valid;
	evaluate_Receive_Frame(_Identifier, pData, pDataSize, pStatus);
	_reply(pData, pDataSize, pStatus);
}

jddFrameAPI::JDD_RxFrame_Identifier C_COMMONAPI_SERVER_NetworkAPI_JDD::MCU_To_TCU_JDD_Signal_Mapping(NTW_RXMSG_Key mcu_key)
{
	std::map<C_COMMONAPI_SERVER_NetworkAPI_JDD::NTW_RXMSG_Key, jddFrameAPI::JDD_RxFrame_Identifier> MCU_to_TCU_JDD_MAP =
		{
			{NTW_RXMSG_Key::NTW_RX_JDAFrame, jddFrameAPI::JDD_RxFrame_Identifier::Literal::JOURNAL_ALERTES},
			{NTW_RXMSG_Key::NTW_RX_JDDFrameMFCM_Mx1, jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_CMF_1},
			{NTW_RXMSG_Key::NTW_RX_JDDFrameMFCM_Mx2, jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_CMF_2},
			{NTW_RXMSG_Key::NTW_RX_JDDFrameDCDC_Mx1, jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_OBC_1},
			{NTW_RXMSG_Key::NTW_RX_JDDFrameDCDC_Mx2, jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_OBC_2},
			{NTW_RXMSG_Key::NTW_RX_JDDFrameVCU_Mx1, jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_VCU_1},
			{NTW_RXMSG_Key::NTW_RX_JDDFrameVCU_Mx2, jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_VCU_2},
			{NTW_RXMSG_Key::NTW_RX_JDDFrameMCU_Mx1, jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_MCU_1},
			{NTW_RXMSG_Key::NTW_RX_JDDFrameMCU_Mx2, jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_MCU_2},
			{NTW_RXMSG_Key::NTW_RX_JDDFrameESP_Mx1, jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_UC_1},
			{NTW_RXMSG_Key::NTW_RX_JDDFrameESP_Mx2, jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_UC_2},
			{NTW_RXMSG_Key::NTW_RX_JDDFrameTBMU_Mx1, jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_TBMU_1},
			{NTW_RXMSG_Key::NTW_RX_JDDFrameTBMU_Mx2, jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_TBMU_2},
			{NTW_RXMSG_Key::NTW_RX_JDDFrameAVAS_Mx1, jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_AVAS_1},
			{NTW_RXMSG_Key::NTW_RX_JDDFrameAVAS_Mx2, jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_AVAS_2},
			{NTW_RXMSG_Key::NTW_RX_JDDFrameECM_Mx1, jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_CMM_1},
			{NTW_RXMSG_Key::NTW_RX_JDDFrameECM_Mx2, jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_CMM_2},
			{NTW_RXMSG_Key::NTW_RX_JDDFrameTCU_Mx1, jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_BV_1},
			{NTW_RXMSG_Key::NTW_RX_JDDFrameTCU_Mx2, jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_BV_2},
			{NTW_RXMSG_Key::NTW_RX_JDDFrameEPS_Mx1, jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_DIRA_1},
			{NTW_RXMSG_Key::NTW_RX_JDDFrameEPS_Mx2, jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_DIRA_2},
			{NTW_RXMSG_Key::NTW_RX_JDDFrameLVNSD_Mx1, jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_LVNSD_1},
			{NTW_RXMSG_Key::NTW_RX_JDDFrameLVNSD_Mx2, jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_LVNSD_2},
			{NTW_RXMSG_Key::NTW_RX_JDDAFrameGSM_Mx1, jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_ESM_1},
			{NTW_RXMSG_Key::NTW_RX_JDDAFrameGSM_Mx2, jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_ESM_2},
			{NTW_RXMSG_Key::NTW_RX_JDDFramePLU_Mx1, jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_PLUS_1},
			{NTW_RXMSG_Key::NTW_RX_JDDFramePLU_Mx2, jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_PLUS_2},
			{NTW_RXMSG_Key::NTW_RX_JDDFramePEPS_Mx1, jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_PEPS_1},
			{NTW_RXMSG_Key::NTW_RX_JDDFramePEPS_Mx2, jddFrameAPI::JDD_RxFrame_Identifier::Literal::JDD_PEPS_2}
		};
	return MCU_to_TCU_JDD_MAP[mcu_key];
}
