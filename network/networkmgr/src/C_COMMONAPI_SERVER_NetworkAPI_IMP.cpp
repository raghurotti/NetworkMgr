#include "C_CONTROLLER_IMP.h"
#include "C_COMMONAPI_SERVER_NetworkAPI_IMP.h"

using namespace nre;

C_COMMONAPI_SERVER_NetworkAPI_IMP::C_COMMONAPI_SERVER_NetworkAPI_IMP(
		C_CONTROLLER_IMP *p_ctrl) : C_COMMONAPI_SERVER_NetworkManagerAPI_GEN(), m_ctrl(p_ctrl)
{
}

C_COMMONAPI_SERVER_NetworkAPI_IMP::~C_COMMONAPI_SERVER_NetworkAPI_IMP()
{
}

void C_COMMONAPI_SERVER_NetworkAPI_IMP::init(void)
{
	InitInterface();
}

void C_COMMONAPI_SERVER_NetworkAPI_IMP::NTW_COMM_Get_State(const std::shared_ptr<CommonAPI::ClientId> _client, NTW_COMM_Get_StateReply_t _reply)
{
	/* TODO: Get member variable , recheck after MCU changes?*/
	::NetworkManager::NetworkTypes::NTW_COMM_State _pNTW_COMM_State = NetworkManager::NetworkTypes::NTW_COMM_State::NTW_COMM_STATE_ON;
	_reply(_pNTW_COMM_State);
}

void C_COMMONAPI_SERVER_NetworkAPI_IMP::NTW_COMM_isSynchronized(const std::shared_ptr<CommonAPI::ClientId> _client, NTW_COMM_isSynchronizedReply_t _reply)
{
	(void)_client;
	bool pIsSynchronized = m_ctrl->getCommonapiClient().getNWSyncState();
	_reply(pIsSynchronized);
}

void C_COMMONAPI_SERVER_NetworkAPI_IMP::notifyDataReceived(uint32_t dataNo, std::vector<uint8_t> payload)
{
	ClassLog(DLT_LOG_VERBOSE) << "notifyDataReceived: data "<<dataNo<< C_DLT_LOG::endl;
	switch (dataNo)
	{
		case rawCanSinal::NTW_RX_SIGNAL_ETAT_PRINCIP_SEV:
			{
				auto data = extractFromPayload<uint8_t>(payload, 0);
				NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_SIG_ETAT_PRINCIP_SEV::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_SIG_ETAT_PRINCIP_SEV::Literal>(data);
				this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTESETAT_PRINCIP_SEVEvent(sig_val);
				m_ctrl->getLegatoServer().broadcastSLIEvent(payload);
				ClassLog(DLT_LOG_VERBOSE) << "Broadcast NTW_RX_SIGNAL_ETAT_PRINCIP_SEV Data: "<<sig_val <<C_DLT_LOG::endl;
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ECALL_CRASH:
			{
				auto data = extractFromPayload<uint8_t>(payload, 0);
				NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_INFO_CRASH_SIG_ECALL_CRASH::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_INFO_CRASH_SIG_ECALL_CRASH::Literal>(data);
				this->fireNTW_NOTIFICATION_HS3_ETAT_INFO_CRASHECALL_CRASHEvent(sig_val);
				m_ctrl->getLegatoServer().broadcastEcallCrashEvent(payload);
				ClassLog(DLT_LOG_VERBOSE) << "Broadcast NTW_RX_SIGNAL_ECALL_CRASH Data: "<<sig_val <<C_DLT_LOG::endl;
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_VDS_1:
			{
				auto data = extractFromPayload<uint8_t>(payload, 0);
				this->fireNTW_NOTIFICATION_HS3_VIN_VDSVDS_1Event(data);
				m_ctrl->getLegatoServer().broadcastVDS_1Event(payload);
				ClassLog(DLT_LOG_VERBOSE) << "Broadcast NTW_RX_SIGNAL_VDS_1 Data: "<<data <<C_DLT_LOG::endl;
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_VDS_2:
			{
				auto data = extractFromPayload<uint8_t>(payload, 0);
				this->fireNTW_NOTIFICATION_HS3_VIN_VDSVDS_2Event(data);
				m_ctrl->getLegatoServer().broadcastVDS_2Event(payload);
				ClassLog(DLT_LOG_VERBOSE) << "Broadcast NTW_RX_SIGNAL_VDS_2 Data: "<<data <<C_DLT_LOG::endl;
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_VDS_3:
			{
				auto data = extractFromPayload<uint8_t>(payload, 0);
				this->fireNTW_NOTIFICATION_HS3_VIN_VDSVDS_3Event(data);
				m_ctrl->getLegatoServer().broadcastVDS_3Event(payload);
				ClassLog(DLT_LOG_VERBOSE) << "Broadcast NTW_RX_SIGNAL_VDS_3 Data: "<<data <<C_DLT_LOG::endl;
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_VDS_4:
			{
				auto data = extractFromPayload<uint8_t>(payload, 0);
				this->fireNTW_NOTIFICATION_HS3_VIN_VDSVDS_4Event(data);
				m_ctrl->getLegatoServer().broadcastVDS_4Event(payload);
				ClassLog(DLT_LOG_VERBOSE) << "Broadcast NTW_RX_SIGNAL_VDS_4 Data: "<<data <<C_DLT_LOG::endl;
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_VDS_5:
			{
				auto data = extractFromPayload<uint8_t>(payload, 0);
				this->fireNTW_NOTIFICATION_HS3_VIN_VDSVDS_5Event(data);
				m_ctrl->getLegatoServer().broadcastVDS_5Event(payload);
				ClassLog(DLT_LOG_VERBOSE) << "Broadcast NTW_RX_SIGNAL_VDS_5 Data: "<<data <<C_DLT_LOG::endl;
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_VDS_6:
			{
				auto data = extractFromPayload<uint8_t>(payload, 0);
				this->fireNTW_NOTIFICATION_HS3_VIN_VDSVDS_6Event(data);
				m_ctrl->getLegatoServer().broadcastVDS_6Event(payload);
				ClassLog(DLT_LOG_VERBOSE) << "Broadcast NTW_RX_SIGNAL_VDS_6 Data: "<<data <<C_DLT_LOG::endl;
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BOUC_CEINT_PASS:
			{
				auto data = extractFromPayload<uint8_t>(payload, 0);
				NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_12_SIG_BOUC_CEINT_PASS::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_12_SIG_BOUC_CEINT_PASS::Literal>(data);
				this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_PASSEvent(sig_val);
				m_ctrl->getLegatoServer().broadcastBouc_Ceint_PASSEvent(payload);
				ClassLog(DLT_LOG_VERBOSE) << "Broadcast NTW_RX_SIGNAL_BOUC_CEINT_PASS Data: "<<sig_val <<C_DLT_LOG::endl;
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BOUC_CEINT_AVMIL:
			{
				auto data = extractFromPayload<uint8_t>(payload, 0);
				NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_12_SIG_BOUC_CEINT_AVMIL::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_12_SIG_BOUC_CEINT_AVMIL::Literal>(data);
				this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AVMILEvent(sig_val);
				m_ctrl->getLegatoServer().broadcastBouc_Ceint_AVMILEvent(payload);
				ClassLog(DLT_LOG_VERBOSE) << "Broadcast NTW_RX_SIGNAL_BOUC_CEINT_AVMIL Data: "<<sig_val <<C_DLT_LOG::endl;
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BOUC_CEINT_AR2MIL:
			{
				auto data = extractFromPayload<uint8_t>(payload, 0);
				NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_12_SIG_BOUC_CEINT_AR2MIL::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_12_SIG_BOUC_CEINT_AR2MIL::Literal>(data);
				this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR2MILEvent(sig_val);
				m_ctrl->getLegatoServer().broadcastBouc_Ceint_AR2MILEvent(payload);
				ClassLog(DLT_LOG_VERBOSE) << "Broadcast NTW_RX_SIGNAL_BOUC_CEINT_AR2MIL Data: "<<sig_val <<C_DLT_LOG::endl;
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BOUC_CEINT_AR2D:
			{
				auto data = extractFromPayload<uint8_t>(payload, 0);
				NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_12_SIG_BOUC_CEINT_AR2D::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_12_SIG_BOUC_CEINT_AR2D::Literal>(data);
				this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR2DEvent(sig_val);
				m_ctrl->getLegatoServer().broadcastBouc_Ceint_AR2DEvent(payload);
				ClassLog(DLT_LOG_VERBOSE) << "Broadcast NTW_RX_SIGNAL_BOUC_CEINT_AR2D Data: "<<sig_val <<C_DLT_LOG::endl;
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BOUC_CEINT_AR2G:
			{
				auto data = extractFromPayload<uint8_t>(payload, 0);
				NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_12_SIG_BOUC_CEINT_AR2G::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_12_SIG_BOUC_CEINT_AR2G::Literal>(data);
				this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR2GEvent(sig_val);
				m_ctrl->getLegatoServer().broadcastBouc_Ceint_AR2GEvent(payload);
				ClassLog(DLT_LOG_VERBOSE) << "Broadcast NTW_RX_SIGNAL_BOUC_CEINT_AR2G Data: "<<sig_val <<C_DLT_LOG::endl;
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BOUC_CEINT_AR3G:
			{
				auto data = extractFromPayload<uint8_t>(payload, 0);
				NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_12_SIG_BOUC_CEINT_AR3G::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_12_SIG_BOUC_CEINT_AR3G::Literal>(data);
				this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR3GEvent(sig_val);
				m_ctrl->getLegatoServer().broadcastBouc_Ceint_AR3GEvent(payload);
				ClassLog(DLT_LOG_VERBOSE) << "Broadcast NTW_RX_SIGNAL_BOUC_CEINT_AR3G Data: "<<sig_val <<C_DLT_LOG::endl;
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BOUC_CEINT_AR3D:
			{
				auto data = extractFromPayload<uint8_t>(payload, 0);
				NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_12_SIG_BOUC_CEINT_AR3D::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_12_SIG_BOUC_CEINT_AR3D::Literal>(data);
				this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR3DEvent(sig_val);
				m_ctrl->getLegatoServer().broadcastBouc_Ceint_AR3DEvent(payload);
				ClassLog(DLT_LOG_VERBOSE) << "Broadcast NTW_RX_SIGNAL_BOUC_CEINT_AR3D Data: "<<sig_val <<C_DLT_LOG::endl;
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BOUC_CEINT_COND:
			{
				auto data = extractFromPayload<uint8_t>(payload, 0);
				NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_12_SIG_BOUC_CEINT_COND::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_12_SIG_BOUC_CEINT_COND::Literal>(data);
				this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_CONDEvent(sig_val);
				m_ctrl->getLegatoServer().broadcastBouc_Ceint_CONDEvent(payload);
				ClassLog(DLT_LOG_VERBOSE) << "Broadcast NTW_RX_SIGNAL_BOUC_CEINT_COND Data: "<<sig_val <<C_DLT_LOG::endl;
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HS3_BSI_INF_PRG_CLIM__RETOUR_ETAT_PRECOND:
			{
				auto data = extractFromPayload<uint8_t>(payload, 0);
				NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_SIG_RETOUR_ETAT_PRECOND::Literal myVar = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_SIG_RETOUR_ETAT_PRECOND::Literal>(data);
				this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIMRETOUR_ETAT_PRECONDEvent(myVar);
				ClassLog(DLT_LOG_VERBOSE) << "Broadcast NTW_RX_SIGNAL_HS3_BSI_INF_PRG_CLIM__RETOUR_ETAT_PRECOND Data: "<<myVar <<C_DLT_LOG::endl;
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HS3_CDE_BSRF_16_HV_BATT_REAL_VOLT_HD:
			{
				auto data = extractFromPayload<float>(payload, 0);
				this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_16HV_BATT_REAL_VOLT_HDEvent(data);
				ClassLog(DLT_LOG_VERBOSE) << "Broadcast NTW_RX_SIGNAL_HS3_CDE_BSRF_16_HV_BATT_REAL_VOLT_HD Data: "<<data <<C_DLT_LOG::endl;
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_SC_INFO_BCM_442h_VCU_CHARG_TYPE:
			{
				auto data = extractFromPayload<uint8_t>(payload, 0);
				NetworkManager::NetworkTypes::t_s_MSG_SC_INFO_BCM_442h_SIG_VCU_CHARG_TYPE::Literal myVar = static_cast<NetworkManager::NetworkTypes::t_s_MSG_SC_INFO_BCM_442h_SIG_VCU_CHARG_TYPE::Literal>(data);
				this->fireNTW_NOTIFICATION_SC_INFO_BCM_442hVCU_CHARG_TYPEEvent(myVar);
				ClassLog(DLT_LOG_VERBOSE) << "Broadcast NTW_RX_SIGNAL_SC_INFO_BCM_442h_VCU_CHARG_TYPE Data: "<<myVar <<C_DLT_LOG::endl;
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HS3_DAT_TBMU_494_TOTAL_HV_BATT_NEGATIVE_ENERGY:
			{
				auto data = extractFromPayload<uint16_t>(payload, 0);
				this->fireNTW_NOTIFICATION_HS3_DAT_TBMU_494TOTAL_HV_BATT_NEGATIVE_ENERGYEvent(data);
				ClassLog(DLT_LOG_VERBOSE) << "Broadcast NTW_RX_SIGNAL_HS3_DAT_TBMU_494_TOTAL_HV_BATT_NEGATIVE_ENERGY Data: "<<data <<C_DLT_LOG::endl;
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HS3_ETAT_HDC_3_STEERWHL_PUSH_1:
			{
				auto data = extractFromPayload<uint8_t>(payload, 0);
				NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_HDC_3_SIG_STEERWHL_PUSH_1::Literal myVar = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_HDC_3_SIG_STEERWHL_PUSH_1::Literal>(data);
				this->fireNTW_NOTIFICATION_HS3_ETAT_HDC_3STEERWHL_PUSH_1Event(myVar);
				ClassLog(DLT_LOG_VERBOSE) << "Broadcast NTW_RX_SIGNAL_HS3_ETAT_HDC_3_STEERWHL_PUSH_1 Data: "<<myVar <<C_DLT_LOG::endl;
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HS3_ETAT_HDC_3_STEERWHL_PUSH_2:
			{
				auto data = extractFromPayload<uint8_t>(payload, 0);
				NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_HDC_3_SIG_STEERWHL_PUSH_2::Literal myVar = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_HDC_3_SIG_STEERWHL_PUSH_2::Literal>(data);
				this->fireNTW_NOTIFICATION_HS3_ETAT_HDC_3STEERWHL_PUSH_2Event(myVar);
				ClassLog(DLT_LOG_VERBOSE) << "Broadcast NTW_RX_SIGNAL_HS3_ETAT_HDC_3_STEERWHL_PUSH_2 Data: "<<myVar <<C_DLT_LOG::endl;
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HS3_ETAT_HDC_3_STEERWHL_PUSH_3:
			{
				auto data = extractFromPayload<uint8_t>(payload, 0);
				NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_HDC_3_SIG_STEERWHL_PUSH_3::Literal myVar = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_HDC_3_SIG_STEERWHL_PUSH_3::Literal>(data);
				this->fireNTW_NOTIFICATION_HS3_ETAT_HDC_3STEERWHL_PUSH_3Event(myVar);
				ClassLog(DLT_LOG_VERBOSE) << "Broadcast NTW_RX_SIGNAL_HS3_ETAT_HDC_3_STEERWHL_PUSH_3 Data: "<<myVar <<C_DLT_LOG::endl;
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HS3_ETAT_HDC_3_STEERWHL_PUSH_4:
			{
				auto data = extractFromPayload<uint8_t>(payload, 0);
				NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_HDC_3_SIG_STEERWHL_PUSH_4::Literal myVar = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_HDC_3_SIG_STEERWHL_PUSH_4::Literal>(data);
				this->fireNTW_NOTIFICATION_HS3_ETAT_HDC_3STEERWHL_PUSH_4Event(myVar);
				ClassLog(DLT_LOG_VERBOSE) << "Broadcast NTW_RX_SIGNAL_HS3_ETAT_HDC_3_STEERWHL_PUSH_4 Data: "<<myVar <<C_DLT_LOG::endl;
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HS3_ETAT_HDC_3_STEERWHL_PUSH_5:
			{
				auto data = extractFromPayload<uint8_t>(payload, 0);
				NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_HDC_3_SIG_STEERWHL_PUSH_5::Literal myVar = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_HDC_3_SIG_STEERWHL_PUSH_5::Literal>(data);
				this->fireNTW_NOTIFICATION_HS3_ETAT_HDC_3STEERWHL_PUSH_5Event(myVar);
				ClassLog(DLT_LOG_VERBOSE) << "Broadcast NTW_RX_SIGNAL_HS3_ETAT_HDC_3_STEERWHL_PUSH_5 Data: "<<myVar <<C_DLT_LOG::endl;
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HS3_ETAT_HDC_3_STEERWHL_PUSH_6:
			{
				auto data = extractFromPayload<uint8_t>(payload, 0);
				NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_HDC_3_SIG_STEERWHL_PUSH_6::Literal myVar = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_HDC_3_SIG_STEERWHL_PUSH_6::Literal>(data);
				this->fireNTW_NOTIFICATION_HS3_ETAT_HDC_3STEERWHL_PUSH_6Event(myVar);
				ClassLog(DLT_LOG_VERBOSE) << "Broadcast NTW_RX_SIGNAL_HS3_ETAT_HDC_3_STEERWHL_PUSH_6 Data: "<<myVar <<C_DLT_LOG::endl;
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HS3_ETAT_HDC_3_STEERWHL_PUSH_7:
			{
				auto data = extractFromPayload<uint8_t>(payload, 0);
				NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_HDC_3_SIG_STEERWHL_PUSH_7::Literal myVar = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_HDC_3_SIG_STEERWHL_PUSH_7::Literal>(data);
				this->fireNTW_NOTIFICATION_HS3_ETAT_HDC_3STEERWHL_PUSH_7Event(myVar);
				ClassLog(DLT_LOG_VERBOSE) << "Broadcast NTW_RX_SIGNAL_HS3_ETAT_HDC_3_STEERWHL_PUSH_7 Data: "<<myVar <<C_DLT_LOG::endl;
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HS3_ETAT_HDC_3_STEERWHL_PUSH_8:
			{
				auto data = extractFromPayload<uint8_t>(payload, 0);
				NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_HDC_3_SIG_STEERWHL_PUSH_8::Literal myVar = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_HDC_3_SIG_STEERWHL_PUSH_8::Literal>(data);
				this->fireNTW_NOTIFICATION_HS3_ETAT_HDC_3STEERWHL_PUSH_8Event(myVar);
				ClassLog(DLT_LOG_VERBOSE) << "Broadcast NTW_RX_SIGNAL_HS3_ETAT_HDC_3_STEERWHL_PUSH_8 Data: "<<myVar <<C_DLT_LOG::endl;
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HS3_CDE_BSRF_14_HV_BATT_SOE_HD:
			{
				auto data = extractFromPayload<uint16_t>(payload, 0);
				this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_14HV_BATT_SOE_HDEvent(data);
				ClassLog(DLT_LOG_VERBOSE) << "Broadcast NTW_RX_SIGNAL_HS3_CDE_BSRF_14_HV_BATT_SOE_HD Data: "<<data <<C_DLT_LOG::endl;
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HS3_CDE_BSRF_16_HV_BATT_SOH_RES_HD:
			{
				auto data = extractFromPayload<float>(payload, 0);
				this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_16HV_BATT_SOH_RES_HDEvent(data);
				ClassLog(DLT_LOG_VERBOSE) << "Broadcast NTW_RX_SIGNAL_HS3_CDE_BSRF_16_HV_BATT_SOH_RES_HD Data: "<<data <<C_DLT_LOG::endl;
			}
			break;

		case rawCanSinal::NTW_RX_SIGNAL_KEY_POS:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_KEY_POS].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_SC_INFO_BCM_442h_SIG_KEY_POS::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_SC_INFO_BCM_442h_SIG_KEY_POS::Literal>(data);
					this->fireNTW_NOTIFICATION_SC_INFO_BCM_442hKEY_POSEvent(sig_val);
				}
				m_ctrl->getLegatoServer().broadcast_442hKEY_POS_Event(payload);
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BCCM_FUEL_TYPE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BCCM_FUEL_TYPE].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_SC_DRV_INDIC_BCM_2F2h_SIG_BCCM_FUEL_TYPE::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_SC_DRV_INDIC_BCM_2F2h_SIG_BCCM_FUEL_TYPE::Literal>(data);
					this->fireNTW_NOTIFICATION_SC_DRV_INDIC_BCM_2F2hBCCM_FUEL_TYPEEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MINC:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MINC].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_MINC::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_MINC::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_CMB_SIGNALISATIONMINCEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_VITV:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_VITV].enabled)
				{
					auto data = extractFromPayload<uint16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_RAPIDESVITVEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_CONTACT_FREIN_PRK:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_CONTACT_FREIN_PRK].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_6_SIG_CONTACT_FREIN_PRK::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_6_SIG_CONTACT_FREIN_PRK::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_6CONTACT_FREIN_PRKEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HV_BATT_SOH_CAPA_HD:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_HV_BATT_SOH_CAPA_HD].enabled)
				{
					auto data = extractFromPayload<float>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_16HV_BATT_SOH_CAPA_HDEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HV_BATT_SOC:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_HV_BATT_SOC].enabled)
				{
					auto data = extractFromPayload<float>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_RMS2_VCUHV_BATT_SOCEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HV_BATT_ALERT_LOW_SOC:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_HV_BATT_ALERT_LOW_SOC].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_HS1_RMS4_VCU_SIG_HV_BATT_ALERT_LOW_SOC::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_HS1_RMS4_VCU_SIG_HV_BATT_ALERT_LOW_SOC::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_HS1_RMS4_VCUHV_BATT_ALERT_LOW_SOCEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MODE_CHARGE_IN_PROGRESS:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MODE_CHARGE_IN_PROGRESS].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_11_SIG_MODE_CHARGE_IN_PROGRESS::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_11_SIG_MODE_CHARGE_IN_PROGRESS::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_11MODE_CHARGE_IN_PROGRESSEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_AUTONOMIE_ZEV:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_AUTONOMIE_ZEV].enabled)
				{
					auto data = extractFromPayload<uint16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_INFOS_ODB_ZEVAUTONOMIE_ZEVEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_T_EXT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_T_EXT].enabled)
				{
					auto data = extractFromPayload<float>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTEST_EXTEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_VIS_1:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_VIS_1].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_VIN_VISVIS_1Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_VIS_2:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_VIS_2].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_VIN_VISVIS_2Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_VIS_3:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_VIS_3].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_VIN_VISVIS_3Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_VIS_4:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_VIS_4].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_VIN_VISVIS_4Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_VIS_5:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_VIS_5].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_VIN_VISVIS_5Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_VIS_6:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_VIS_6].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_VIN_VISVIS_6Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_VIS_7:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_VIS_7].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_VIN_VISVIS_7Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_VIS_8:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_VIS_8].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_VIN_VISVIS_8Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_WMI_1:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_WMI_1].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_VIN_WMIWMI_1Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_WMI_2:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_WMI_2].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_VIN_WMIWMI_2Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_WMI_3:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_WMI_3].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_VIN_WMIWMI_3Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_FRONT_F_VIT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_FRONT_F_VIT].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_INFO_CRASH_SIG_FRONT_F_VIT::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_INFO_CRASH_SIG_FRONT_F_VIT::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_ETAT_INFO_CRASHFRONT_F_VITEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_FRONT_G_VIT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_FRONT_G_VIT].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_INFO_CRASH_SIG_FRONT_G_VIT::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_INFO_CRASH_SIG_FRONT_G_VIT::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_ETAT_INFO_CRASHFRONT_G_VITEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_FRONT_M_VIT_1:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_FRONT_M_VIT_1].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_INFO_CRASH_SIG_FRONT_M_VIT_1::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_INFO_CRASH_SIG_FRONT_M_VIT_1::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_ETAT_INFO_CRASHFRONT_M_VIT_1Event(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_FRONT_M_VIT_2:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_FRONT_M_VIT_2].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_INFO_CRASH_SIG_FRONT_M_VIT_2::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_INFO_CRASH_SIG_FRONT_M_VIT_2::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_ETAT_INFO_CRASHFRONT_M_VIT_2Event(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_FRONT_REPAR:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_FRONT_REPAR].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_INFO_CRASH_SIG_FRONT_REPAR::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_INFO_CRASH_SIG_FRONT_REPAR::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_ETAT_INFO_CRASHFRONT_REPAREvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ARR_F_VIT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ARR_F_VIT].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_INFO_CRASH_SIG_ARR_F_VIT::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_INFO_CRASH_SIG_ARR_F_VIT::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_ETAT_INFO_CRASHARR_F_VITEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ARR_G_VIT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ARR_G_VIT].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_INFO_CRASH_SIG_ARR_G_VIT::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_INFO_CRASH_SIG_ARR_G_VIT::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_ETAT_INFO_CRASHARR_G_VITEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ARR_M_VIT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ARR_M_VIT].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_INFO_CRASH_SIG_ARR_M_VIT::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_INFO_CRASH_SIG_ARR_M_VIT::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_ETAT_INFO_CRASHARR_M_VITEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ARR_REPAR:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ARR_REPAR].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_INFO_CRASH_SIG_ARR_REPAR::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_INFO_CRASH_SIG_ARR_REPAR::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_ETAT_INFO_CRASHARR_REPAREvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_LAT_F_VIT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_LAT_F_VIT].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_INFO_CRASH_SIG_LAT_F_VIT::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_INFO_CRASH_SIG_LAT_F_VIT::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_ETAT_INFO_CRASHLAT_F_VITEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_LAT_G_VIT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_LAT_G_VIT].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_INFO_CRASH_SIG_LAT_G_VIT::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_INFO_CRASH_SIG_LAT_G_VIT::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_ETAT_INFO_CRASHLAT_G_VITEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_LAT_M_VIT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_LAT_M_VIT].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_INFO_CRASH_SIG_LAT_M_VIT::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_INFO_CRASH_SIG_LAT_M_VIT::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_ETAT_INFO_CRASHLAT_M_VITEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_LAT_REPAR:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_LAT_REPAR].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_INFO_CRASH_SIG_LAT_REPAR::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_INFO_CRASH_SIG_LAT_REPAR::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_ETAT_INFO_CRASHLAT_REPAREvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_T_HUILE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_T_HUILE].enabled)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_ETAT_BSI_TEMP_NIVEAUT_HUILEEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_NIV_CRB:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_NIV_CRB].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_ETAT_BSI_TEMP_NIVEAUNIV_CRBEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_AUTONOMIE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_AUTONOMIE].enabled)
				{
					auto data = extractFromPayload<uint16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_INFOS_ODB_ZEVAUTONOMIE_ZEVEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_KM_TOTAL:
			{
				auto data = extractFromPayload<float>(payload, 0);
				this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTESKM_TOTALEvent(data);
				m_ctrl->getLegatoServer().broadcastKM_TotalEvent(payload);
				ClassLog(DLT_LOG_VERBOSE) << "onCANdataReceived :NTW_RX_SIGNAL_KM_TOTAL " << data << C_DLT_LOG::endl;
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_K_MAINT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_K_MAINT].enabled)
				{
					auto data = extractFromPayload<uint16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_INFOS_MAINTENANCE_EVK_MAINTEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_NB_JOUR_MAINTENANCE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_NB_JOUR_MAINTENANCE].enabled)
				{
					auto data = extractFromPayload<uint16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_INFOS_MAINTENANCE_EVNB_JOUR_MAINTENANCEEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_SIGN_MAINT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_SIGN_MAINT].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_INFOS_MAINTENANCE_EV_SIG_SIGN_MAINT::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_INFOS_MAINTENANCE_EV_SIG_SIGN_MAINT::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_INFOS_MAINTENANCE_EVSIGN_MAINTEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_SIGN_ECHEANCE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_SIGN_ECHEANCE].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_INFOS_MAINTENANCE_EV_SIG_SIGN_ECHEANCE::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_INFOS_MAINTENANCE_EV_SIG_SIGN_ECHEANCE::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_INFOS_MAINTENANCE_EVSIGN_ECHEANCEEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ETAT_GMP:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ETAT_GMP].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_SIG_ETAT_GMP::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_SIG_ETAT_GMP::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTESETAT_GMPEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ACCES_JDA:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ACCES_JDA].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_JOURNAL_ALERTES_SIG_ACCES_JDA::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_JOURNAL_ALERTES_SIG_ACCES_JDA::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_JOURNAL_ALERTESACCES_JDAEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ALERTES:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ALERTES].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_JOURNAL_ALERTESALERTESEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_NB_BLOC:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_NB_BLOC].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_JOURNAL_ALERTES_SIG_NB_BLOC::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_JOURNAL_ALERTES_SIG_NB_BLOC::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_JOURNAL_ALERTESNB_BLOCEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_NUMERO_BLOC:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_NUMERO_BLOC].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_JOURNAL_ALERTES_SIG_NUMERO_BLOC::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_JOURNAL_ALERTES_SIG_NUMERO_BLOC::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_JOURNAL_ALERTESNUMERO_BLOCEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_INFO_CRASH:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_INFO_CRASH].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_INFO_CRASH_SIG_INFO_CRASH::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_INFO_CRASH_SIG_INFO_CRASH::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_ETAT_INFO_CRASHINFO_CRASHEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_PIETON:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_PIETON].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_INFO_CRASH_SIG_PIETON::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_INFO_CRASH_SIG_PIETON::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_ETAT_INFO_CRASHPIETONEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_FEUX_POS:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_FEUX_POS].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_FEUX_POS::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_FEUX_POS::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_CMB_SIGNALISATIONFEUX_POSEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MODE_HEURE_CLIENT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MODE_HEURE_CLIENT].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_3_SIG_MODE_HEURE_CLIENT::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_3_SIG_MODE_HEURE_CLIENT::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTES_3MODE_HEURE_CLIENTEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HEURE_HORLOGE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_HEURE_HORLOGE].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTES_3HEURE_HORLOGEEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MINUTE_HORLOGE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MINUTE_HORLOGE].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTES_3MINUTE_HORLOGEEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_JOUR_HORLOGE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_JOUR_HORLOGE].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTES_3JOUR_HORLOGEEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MOIS_HORLOGE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MOIS_HORLOGE].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_3_SIG_MOIS_HORLOGE::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_3_SIG_MOIS_HORLOGE::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTES_3MOIS_HORLOGEEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ANNEE_HORLOGE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ANNEE_HORLOGE].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTES_3ANNEE_HORLOGEEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_TISTAMPSECURECLKDAY:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_TISTAMPSECURECLKDAY].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_TIME_STAMP_SECURE_CLOCKTISTAMPSECURECLKDAYEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_TISTAMPSECURECLKHR:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_TISTAMPSECURECLKHR].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_TIME_STAMP_SECURE_CLOCKTISTAMPSECURECLKHREvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_TISTAMPSECURECLKMTH:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_TISTAMPSECURECLKMTH].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_TIME_STAMP_SECURE_CLOCKTISTAMPSECURECLKMTHEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_TISTAMPSECURECLKSEC1:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_TISTAMPSECURECLKSEC1].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_TIME_STAMP_SECURE_CLOCKTISTAMPSECURECLKSEC1Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_TISTAMPSECURECLKYR:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_TISTAMPSECURECLKYR].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_TIME_STAMP_SECURE_CLOCKTISTAMPSECURECLKYREvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MODE_CONFIG_VHL:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MODE_CONFIG_VHL].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_2_SIG_MODE_CONFIG_VHL::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_2_SIG_MODE_CONFIG_VHL::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTES_2MODE_CONFIG_VHLEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ETAT_CPO_COND:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ETAT_CPO_COND].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_2_SIG_ETAT_CPO_COND::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_2_SIG_ETAT_CPO_COND::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTES_2ETAT_CPO_CONDEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ETAT_CPO_PASS:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ETAT_CPO_PASS].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_2_SIG_ETAT_CPO_PASS::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_2_SIG_ETAT_CPO_PASS::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTES_2ETAT_CPO_PASSEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_PARC_USINE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_PARC_USINE].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_SIG_PARC_USINE::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_SIG_PARC_USINE::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTESPARC_USINEEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_PULS_CNT_WHEEL_FL:
			{
				auto data = extractFromPayload<uint16_t>(payload, 0);
				this->fireNTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_FLEvent(data);
				m_ctrl->getLegatoServer().broadcastPuls_Cnt_Wheel_FLEvent(payload);
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_PULS_CNT_WHEEL_FR:
			{
				auto data = extractFromPayload<uint16_t>(payload, 0);
				this->fireNTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_FREvent(data);
				m_ctrl->getLegatoServer().broadcastPuls_Cnt_Wheel_FREvent(payload);
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_PULS_CNT_WHEEL_RL:
			{
				auto data = extractFromPayload<uint16_t>(payload, 0);
				this->fireNTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_RLEvent(data);
				m_ctrl->getLegatoServer().broadcastPuls_Cnt_Wheel_RLEvent(payload);
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_PULS_CNT_WHEEL_RR:
			{
				auto data = extractFromPayload<uint16_t>(payload, 0);
				this->fireNTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_RREvent(data);
				m_ctrl->getLegatoServer().broadcastPuls_Cnt_Wheel_RREvent(payload);
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_POS_LEVIER_BV:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_POS_LEVIER_BV].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_9_SIG_POS_LEVIER_BV::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_9_SIG_POS_LEVIER_BV::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_9POS_LEVIER_BVEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_CONSO_INSTANTANEE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_CONSO_INSTANTANEE].enabled)
				{
					auto data = extractFromPayload<float>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_INFOS_GEN_ODBCONSO_INSTANTANEEEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_UNITE_DISTANCE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_UNITE_DISTANCE].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PROFILS_SIG_UNITE_DISTANCE::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PROFILS_SIG_UNITE_DISTANCE::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PROFILSUNITE_DISTANCEEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MINI_CARB:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MINI_CARB].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_8_SIG_MINI_CARB::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_8_SIG_MINI_CARB::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_8MINI_CARBEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_UNITE_VOLUME:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_UNITE_VOLUME].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PROFILS_SIG_UNITE_VOLUME::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PROFILS_SIG_UNITE_VOLUME::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PROFILSUNITE_VOLUMEEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DISTRIBUTION_AVG:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DISTRIBUTION_AVG].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_CLIM_AV_SIG_DISTRIBUTION_AVG::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_CLIM_AV_SIG_DISTRIBUTION_AVG::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_ETAT_CLIM_AVDISTRIBUTION_AVGEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_TYPE_DIR:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_TYPE_DIR].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_SIG_TYPE_DIR::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_SIG_TYPE_DIR::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTESTYPE_DIREvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_SIDE_OF_LATERAL_CRASH:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_SIDE_OF_LATERAL_CRASH].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_INFO_CRASH_SIG_SIDE_OF_LATERAL_CRASH::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_INFO_CRASH_SIG_SIDE_OF_LATERAL_CRASH::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_ETAT_INFO_CRASHSIDE_OF_LATERAL_CRASHEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_FLG_AVOL_ICN:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_FLG_AVOL_ICN].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_HS1_DYN_VOL_SIG_FLG_AVOL_ICN::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_HS1_DYN_VOL_SIG_FLG_AVOL_ICN::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_VOLFLG_AVOL_ICNEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_FLG_INIT_AVOL:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_FLG_INIT_AVOL].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_HS1_DYN_VOL_SIG_FLG_INIT_AVOL::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_HS1_DYN_VOL_SIG_FLG_INIT_AVOL::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_VOLFLG_INIT_AVOLEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_P_ACTI_BREAK_IN_NOTIF:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_P_ACTI_BREAK_IN_NOTIF].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_REMOTE_ACTION_STATUS_SIG_P_ACTI_BREAK_IN_NOTIF::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_REMOTE_ACTION_STATUS_SIG_P_ACTI_BREAK_IN_NOTIF::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_REMOTE_ACTION_STATUSP_ACTI_BREAK_IN_NOTIFEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_RTAB_CHRG_REMAINING_TIME:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_RTAB_CHRG_REMAINING_TIME].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_INFOS_ODB_ZEVRTAB_CHRG_REMAINING_TIMEEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_TOT_ENERGY_ACCUMULATION:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_TOT_ENERGY_ACCUMULATION].enabled)
				{
					auto data = extractFromPayload<float>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_OBFCM_CMM_5TOT_ENERGY_ACCUMULATIONEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_CONSO:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_CONSO].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_RAPIDESCONSOEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_CHIME_MUTE_RES:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_CHIME_MUTE_RES].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_SC_INFO_BCM_442h_SIG_CHIME_MUTE_RES::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_SC_INFO_BCM_442h_SIG_CHIME_MUTE_RES::Literal>(data);
					this->fireNTW_NOTIFICATION_SC_INFO_BCM_442hCHIME_MUTE_RESEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_AUXILIARY_POWER:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_AUXILIARY_POWER].enabled)
				{
					auto data = extractFromPayload<float>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_INFOS_ODB_ZEV_3AUXILIARY_POWEREvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_CONSO_MOY_ZEV_2:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_CONSO_MOY_ZEV_2].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_INFOS_ODB_ZEV_2CONSO_MOY_ZEV_2Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_CONSO_MOY_ZEV_3:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_CONSO_MOY_ZEV_3].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_INFOS_ODB_ZEV_2CONSO_MOY_ZEV_3Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_CONSO_MOY_ZEV_4:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_CONSO_MOY_ZEV_4].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_INFOS_ODB_ZEV_2CONSO_MOY_ZEV_4Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_CONSO_MOY_ZEV_5:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_CONSO_MOY_ZEV_5].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_INFOS_ODB_ZEV_2CONSO_MOY_ZEV_5Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_CONSO_MOY_ZEV_6:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_CONSO_MOY_ZEV_6].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_INFOS_ODB_ZEV_2CONSO_MOY_ZEV_6Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_FATC_CABIN_TEMPERATURE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_FATC_CABIN_TEMPERATURE].enabled)
				{
					auto data = extractFromPayload<float>(payload, 0);
					this->fireNTW_NOTIFICATION_SC_INFO_BCM_442hFATC_CABIN_TEMPERATUREEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_NIV_HUILE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_NIV_HUILE].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_ETAT_BSI_TEMP_NIVEAUNIV_HUILEEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_STATUS_SOC:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_STATUS_SOC].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_5_SIG_STATUS_SOC::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_5_SIG_STATUS_SOC::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_5STATUS_SOCEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_Authorization_install:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_Authorization_install].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PROFILS_2_SIG_Authorization_install::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PROFILS_2_SIG_Authorization_install::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PROFILS_2Authorization_installEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HS3_BSI_INF_PROFILS__FCT_MENU_ILV_ILV:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_HS3_BSI_INF_PROFILS__FCT_MENU_ILV_ILV].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PROFILS_SIG_FCT_MENU_ILV_ILV::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PROFILS_SIG_FCT_MENU_ILV_ILV::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PROFILSFCT_MENU_ILV_ILVEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HS3_UC_FREIN_5ED__ETAT_IND_ROUE_ARG:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_HS3_UC_FREIN_5ED__ETAT_IND_ROUE_ARG].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_UC_FREIN_5ED_SIG_ETAT_IND_ROUE_ARG::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_UC_FREIN_5ED_SIG_ETAT_IND_ROUE_ARG::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_UC_FREIN_5EDETAT_IND_ROUE_ARGEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HS3_UC_FREIN_5ED__ETAT_IND_ROUE_AVD:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_HS3_UC_FREIN_5ED__ETAT_IND_ROUE_AVD].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_UC_FREIN_5ED_SIG_ETAT_IND_ROUE_AVD::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_UC_FREIN_5ED_SIG_ETAT_IND_ROUE_AVD::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_UC_FREIN_5EDETAT_IND_ROUE_AVDEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HS3_UC_FREIN_5ED__ETAT_IND_ROUE_AVG:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_HS3_UC_FREIN_5ED__ETAT_IND_ROUE_AVG].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_UC_FREIN_5ED_SIG_ETAT_IND_ROUE_AVG::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_UC_FREIN_5ED_SIG_ETAT_IND_ROUE_AVG::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_UC_FREIN_5EDETAT_IND_ROUE_AVGEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HS3_CDE_BSRF_7__ETAT_ESSUYAGE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_HS3_CDE_BSRF_7__ETAT_ESSUYAGE].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_7_SIG_ETAT_ESSUYAGE::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_7_SIG_ETAT_ESSUYAGE::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_7ETAT_ESSUYAGEEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HS3_CDE_BSRF_8__CDE_ESV_AR:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_HS3_CDE_BSRF_8__CDE_ESV_AR].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_8_SIG_CDE_ESV_AR::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_8_SIG_CDE_ESV_AR::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_8CDE_ESV_AREvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HS3_CDE_BSRF_8__CDE_ESV:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_HS3_CDE_BSRF_8__CDE_ESV].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_8_SIG_CDE_ESV::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_8_SIG_CDE_ESV::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_8CDE_ESVEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HS3_CDE_BSRF_7__NUM_VITESSE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_HS3_CDE_BSRF_7__NUM_VITESSE].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_7_SIG_NUM_VITESSE::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_7_SIG_NUM_VITESSE::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_7NUM_VITESSEEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HS3_CDE_CMB_SIGNALISATION__FEUX_ROUTE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_HS3_CDE_CMB_SIGNALISATION__FEUX_ROUTE].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_FEUX_ROUTE::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_FEUX_ROUTE::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_CMB_SIGNALISATIONFEUX_ROUTEEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HS3_CDE_CMB_SIGNALISATION__FEUX_CROIS:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_HS3_CDE_CMB_SIGNALISATION__FEUX_CROIS].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_FEUX_CROIS::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_FEUX_CROIS::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_CMB_SIGNALISATIONFEUX_CROISEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HS3_BSI_INF_PROFILS__UNITE_TEMPERATURE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_HS3_BSI_INF_PROFILS__UNITE_TEMPERATURE].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PROFILS_SIG_UNITE_TEMPERATURE::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PROFILS_SIG_UNITE_TEMPERATURE::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PROFILSUNITE_TEMPERATUREEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HS3_CDE_BSRF_3__VITESSE_LACET:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_HS3_CDE_BSRF_3__VITESSE_LACET].enabled)
				{
					auto data = extractFromPayload<float>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_3VITESSE_LACETEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_VCU_CTRL_INPUT_201h__HVBAT_CHARGING_STATUS:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_VCU_CTRL_INPUT_201h__HVBAT_CHARGING_STATUS].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_VCU_CTRL_INPUT_201h_SIG_HVBAT_CHARGING_STATUS::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_VCU_CTRL_INPUT_201h_SIG_HVBAT_CHARGING_STATUS::Literal>(data);
					this->fireNTW_NOTIFICATION_VCU_CTRL_INPUT_201hHVBAT_CHARGING_STATUSEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HS3_DONNEES_BSI_RAPIDES__VITM:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_HS3_DONNEES_BSI_RAPIDES__VITM].enabled)
				{
					auto data = extractFromPayload<float>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_RAPIDESVITMEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HS3_REMOTE_ACTION_REP__REMOTE_LOCK_UNLOCK_STAT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_HS3_REMOTE_ACTION_REP__REMOTE_LOCK_UNLOCK_STAT].enabled)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_REMOTE_ACTION_REP_SIG_REMOTE_LOCK_UNLOCK_STAT::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_REMOTE_ACTION_REP_SIG_REMOTE_LOCK_UNLOCK_STAT::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_REMOTE_ACTION_REPREMOTE_LOCK_UNLOCK_STATEvent(sig_val);
				}
			}

			break;
		case rawCanSinal::NTW_RX_SIGNAL_CRASH_MAX_DELTA_VX_oETAT_INFO_CRASH_19:
			{
				auto data = extractFromPayload<int16_t>(payload, 0);
				this->fireNTW_NOTIFICATION_ETAT_INFO_CRASH_19CRASH_MAX_DELTA_VXEvent(data);
				m_ctrl->getLegatoServer().broadcastCrash_MAX_Delta_VXEvent(payload);
				ClassLog(DLT_LOG_VERBOSE) << "onCANdataReceived :NTW_RX_SIGNAL_CRASH_MAX_DELTA_VX_oETAT_INFO_CRASH_19 " << data << C_DLT_LOG::endl;
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_CRASH_MAX_DELTA_VY_oETAT_INFO_CRASH_19:
			{
				auto data = extractFromPayload<int16_t>(payload, 0);
				this->fireNTW_NOTIFICATION_ETAT_INFO_CRASH_19CRASH_MAX_DELTA_VYEvent(data);
				m_ctrl->getLegatoServer().broadcastCrash_MAX_Delta_VYEvent(payload);
				ClassLog(DLT_LOG_VERBOSE) << "onCANdataReceived :NTW_RX_SIGNAL_CRASH_MAX_DELTA_VY_oETAT_INFO_CRASH_19 " << data << C_DLT_LOG::endl;
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_CRASH_MAX_DELTA_V_RANGE_oETAT_INFO_CRASH_19:
			{
				auto data = extractFromPayload<uint16_t>(payload, 0);
				this->fireNTW_NOTIFICATION_ETAT_INFO_CRASH_19CRASH_MAX_DELTA_V_RANGEEvent(data);
				m_ctrl->getLegatoServer().broadcastCrash_MAX_Delta_V_RANGEEvent(payload);
				ClassLog(DLT_LOG_VERBOSE) << "onCANdataReceived :NTW_RX_SIGNAL_CRASH_MAX_DELTA_V_RANGE_oETAT_INFO_CRASH_19 " << data << C_DLT_LOG::endl;
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_TEAU:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_TEAU].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTESTEAUEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_FCT_PRIVACY_MODE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_FCT_PRIVACY_MODE].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PROFILS_2_SIG_FCT_PRIVACY_MODE::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PROFILS_2_SIG_FCT_PRIVACY_MODE::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PROFILS_2FCT_PRIVACY_MODEEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_AFFICHAGE_HORLOGE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_AFFICHAGE_HORLOGE].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_3_SIG_AFFICHAGE_HORLOGE::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_3_SIG_AFFICHAGE_HORLOGE::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTES_3AFFICHAGE_HORLOGEEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_CONSO_INST_PCT_PWT_ELEC:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_CONSO_INST_PCT_PWT_ELEC].enabled == 1)
				{
					auto data = extractFromPayload<uint16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_CDE_PACK_DYN_2CONSO_INST_PCT_PWT_ELECEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_CONSO_INST_PCT_CFT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_CONSO_INST_PCT_CFT].enabled == 1)
				{
					auto data = extractFromPayload<uint16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_CDE_PACK_DYN_2CONSO_INST_PCT_CFTEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_CONSO_TRIP_ELEC_PWT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_CONSO_TRIP_ELEC_PWT].enabled == 1)
				{
					auto data = extractFromPayload<float>(payload, 0);
					this->fireNTW_NOTIFICATION_INFO_IHM_5CONSO_TRIP_ELEC_PWTEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_CONSO_TRIP_OTHER:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_CONSO_TRIP_OTHER].enabled == 1)
				{
					auto data = extractFromPayload<float>(payload, 0);
					this->fireNTW_NOTIFICATION_INFO_IHM_5CONSO_TRIP_OTHEREvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_CONSO_TRIP_ELEC_PWT_REGE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_CONSO_TRIP_ELEC_PWT_REGE].enabled == 1)
				{
					auto data = extractFromPayload<float>(payload, 0);
					this->fireNTW_NOTIFICATION_INFO_IHM_5CONSO_TRIP_ELEC_PWT_REGEEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ETAT_MELAV:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ETAT_MELAV].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_INFOS_STT_ET_HY_SIG_ETAT_MELAV::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_INFOS_STT_ET_HY_SIG_ETAT_MELAV::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_INFOS_STT_ET_HYETAT_MELAVEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ETAT_MEL:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ETAT_MEL].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_INFOS_STT_ET_HY_SIG_ETAT_MEL::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_INFOS_STT_ET_HY_SIG_ETAT_MEL::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_INFOS_STT_ET_HYETAT_MELEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_SOC_BATT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_SOC_BATT].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_INFOS_HYBRIDESOC_BATTEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_RESTBATTENERGY:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_RESTBATTENERGY].enabled == 1)
				{
					auto data = extractFromPayload<uint16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_RMS6_VCU_543BMS_RESTBATTENERGYEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP1:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP1].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP1Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP2:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP2].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP2Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP3:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP3].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP3Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP4:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP4].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP4Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP5:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP5].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP5Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP6:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP6].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP6Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP7:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP7].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP7Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP8:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP8].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP8Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP9:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP9].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP9Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP10:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP10].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP10Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP11:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP11].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP11Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP12:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP12].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP12Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP13:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP13].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP13Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP14:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP14].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP14Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP15:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP15].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP15Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP16:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP16].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP16Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP17:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP17].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP17Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP18:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP18].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP18Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP19:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP19].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP19Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP20:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP20].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP20Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP21:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP21].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP21Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP22:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP22].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP22Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP23:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP23].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP23Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP24:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP24].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP24Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP25:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP25].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP25Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP26:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP26].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP26Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP27:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP27].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP27Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP28:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP28].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP28Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP29:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP29].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP29Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP30:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP30].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP30Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP31:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP31].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP31Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP32:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP32].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP32Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP33:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP33].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP33Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP34:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP34].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP34Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP35:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP35].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP35Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP36:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP36].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP36Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP37:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP37].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP37Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP38:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP38].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP38Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP39:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP39].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP39Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP40:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP40].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP40Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP41:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP41].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP41Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP42:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP42].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP42Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP43:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP43].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP43Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP44:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP44].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP44Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP45:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP45].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP45Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP46:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP46].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP46Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP47:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP47].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP47Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP48:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP48].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP48Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP49:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP49].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP49Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP50:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP50].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP50Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP51:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP51].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP51Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP52:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP52].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP52Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP53:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP53].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP53Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP54:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_PROBETEMP54].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU3F4BMS_PROBETEMP54Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HV_BATT_TEMP_AVG:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_HV_BATT_TEMP_AVG].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_15HV_BATT_TEMP_AVGEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_REMAININGBATTCAPACITY:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_REMAININGBATTCAPACITY].enabled == 1)
				{
					auto data = extractFromPayload<float>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_RMS5_VCUBMS_REMAININGBATTCAPACITYEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_POS_LEVIER_BV_AFFICH:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_POS_LEVIER_BV_AFFICH].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_V2_BV_489_SIG_POS_LEVIER_BV_AFFICH::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_V2_BV_489_SIG_POS_LEVIER_BV_AFFICH::Literal>(data);
					this->fireNTW_NOTIFICATION_V2_BV_489POS_LEVIER_BV_AFFICHEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ACCEL_LONGI_ROUES:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ACCEL_LONGI_ROUES].enabled == 1)
				{
					auto data = extractFromPayload<float>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_3ACCEL_LONGI_ROUESEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_EFCMNT_PDLE_ACCEL:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_EFCMNT_PDLE_ACCEL].enabled == 1)
				{
					auto data = extractFromPayload<float>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_4EFCMNT_PDLE_ACCELEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_VITESSE_VEHICULE_ROUES:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_VITESSE_VEHICULE_ROUES].enabled == 1)
				{
					auto data = extractFromPayload<float>(payload, 0);
					this->fireNTW_NOTIFICATION_ABR_38DVITESSE_VEHICULE_ROUESEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_FAULT_PULS_CNT_FL:
			{
				auto data = extractFromPayload<uint8_t>(payload, 0);
				NetworkManager::NetworkTypes::t_s_MSG_HS3_HS1_DYN_UCF_SIG_FAULT_PULS_CNT_FL::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_HS1_DYN_UCF_SIG_FAULT_PULS_CNT_FL::Literal>(data);
				this->fireNTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_FLEvent(sig_val);
				m_ctrl->getLegatoServer().broadcastFault_Puls_Cnt_FLEvent(payload);
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_FAULT_PULS_CNT_FR:
			{
				auto data = extractFromPayload<uint8_t>(payload, 0);
				NetworkManager::NetworkTypes::t_s_MSG_HS3_HS1_DYN_UCF_SIG_FAULT_PULS_CNT_FR::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_HS1_DYN_UCF_SIG_FAULT_PULS_CNT_FR::Literal>(data);
				this->fireNTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_FREvent(sig_val);
				m_ctrl->getLegatoServer().broadcastFault_Puls_Cnt_FREvent(payload);
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_FAULT_PULS_CNT_RL:
			{
				auto data = extractFromPayload<uint8_t>(payload, 0);
				NetworkManager::NetworkTypes::t_s_MSG_HS3_HS1_DYN_UCF_SIG_FAULT_PULS_CNT_RL::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_HS1_DYN_UCF_SIG_FAULT_PULS_CNT_RL::Literal>(data);
				this->fireNTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_RLEvent(sig_val);
				m_ctrl->getLegatoServer().broadcastFault_Puls_Cnt_RLEvent(payload);
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_FAULT_PULS_CNT_RR:
			{
				auto data = extractFromPayload<uint8_t>(payload, 0);
				NetworkManager::NetworkTypes::t_s_MSG_HS3_HS1_DYN_UCF_SIG_FAULT_PULS_CNT_RR::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_HS1_DYN_UCF_SIG_FAULT_PULS_CNT_RR::Literal>(data);
				this->fireNTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_RREvent(sig_val);
				m_ctrl->getLegatoServer().broadcastFault_Puls_Cnt_RREvent(payload);
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DISTANCE_ROUES:
			{
				auto data = extractFromPayload<float>(payload, 0);
				this->fireNTW_NOTIFICATION_ABR_38DDISTANCE_ROUESEvent(data);
				ClassLog(DLT_LOG_VERBOSE) << "onCANdataReceived :NTW_RX_SIGNAL_DISTANCE_ROUES " << data << C_DLT_LOG::endl;
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ACCEL_LONGI_CALIB:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ACCEL_LONGI_CALIB].enabled == 1)
				{
					auto data = extractFromPayload<float>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_3ACCEL_LONGI_CALIBEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ACCEL_LAT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ACCEL_LAT].enabled == 1)
				{
					auto data = extractFromPayload<float>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_2ACCEL_LATEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_VITESSE_LACET_BRUTE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_VITESSE_LACET_BRUTE].enabled == 1)
				{
					auto data = extractFromPayload<float>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_2VITESSE_LACET_BRUTEEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_INFO_CMDM_MODE_VHL:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_INFO_CMDM_MODE_VHL].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_INFO_IHM_SIG_INFO_CMDM_MODE_VHL::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_INFO_IHM_SIG_INFO_CMDM_MODE_VHL::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_INFO_IHMINFO_CMDM_MODE_VHLEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_CLIGNO_G:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_CLIGNO_G].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_CLIGNO_G::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_CLIGNO_G::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_CMB_SIGNALISATIONCLIGNO_GEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_CLIGNO_D:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_CLIGNO_D].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_CLIGNO_D::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_CLIGNO_D::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_CMB_SIGNALISATIONCLIGNO_DEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ETAT_CLIGNOTANTS:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ETAT_CLIGNOTANTS].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_SIG_ETAT_CLIGNOTANTS::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_SIG_ETAT_CLIGNOTANTS::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTESETAT_CLIGNOTANTSEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ANGLE_VOLANT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ANGLE_VOLANT].enabled == 1)
				{
					auto data = extractFromPayload<float>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_VOLANGLE_VOLANTEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_CPT_TEMPOREL:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_CPT_TEMPOREL].enabled == 1)
				{
					auto data = extractFromPayload<float>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTES_2CPT_TEMPORELEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_PRESENCE_RQUE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_PRESENCE_RQUE].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS5_ETAT_TIM_SIG_PRESENCE_RQUE::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS5_ETAT_TIM_SIG_PRESENCE_RQUE::Literal>(data);
					this->fireNTW_NOTIFICATION_HS5_ETAT_TIMPRESENCE_RQUEEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DRIVER_DETECT_CHANGE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DRIVER_DETECT_CHANGE].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_IVC_D_SIG_DRIVER_DETECT_CHANGE::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_IVC_D_SIG_DRIVER_DETECT_CHANGE::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_ETAT_IVC_DDRIVER_DETECT_CHANGEEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ETAT_IND_ROUE_ARD:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ETAT_IND_ROUE_ARD].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_UC_FREIN_5ED_SIG_ETAT_IND_ROUE_ARD::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_UC_FREIN_5ED_SIG_ETAT_IND_ROUE_ARD::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_UC_FREIN_5EDETAT_IND_ROUE_ARDEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DIST_PARCOURUE_TRAJET:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DIST_PARCOURUE_TRAJET].enabled == 1)
				{
					auto data = extractFromPayload<uint16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_INFOS_ODB_ZEV_3DIST_PARCOURUE_TRAJETEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_CONSO_MOY_ZEV_TRAJ:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_CONSO_MOY_ZEV_TRAJ].enabled == 1)
				{
					auto data = extractFromPayload<float>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_INFOS_ODB_ZEV_2CONSO_MOY_ZEV_TRAJEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_CONSO_MOY_ZEV_1:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_CONSO_MOY_ZEV_1].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_INFOS_ODB_ZEV_2CONSO_MOY_ZEV_1Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_VCU_CTRL_GEAR_POS_INFO:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_VCU_CTRL_GEAR_POS_INFO].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_VCU_CTRL_INPUT_201h_SIG_VCU_CTRL_GEAR_POS_INFO::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_VCU_CTRL_INPUT_201h_SIG_VCU_CTRL_GEAR_POS_INFO::Literal>(data);
					this->fireNTW_NOTIFICATION_VCU_CTRL_INPUT_201hVCU_CTRL_GEAR_POS_INFOEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_REQ_VOL_CTRL:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_REQ_VOL_CTRL].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_SC_DRV_INDIC_BCM_2F2h_SIG_REQ_VOL_CTRL::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_SC_DRV_INDIC_BCM_2F2h_SIG_REQ_VOL_CTRL::Literal>(data);
					this->fireNTW_NOTIFICATION_SC_DRV_INDIC_BCM_2F2hREQ_VOL_CTRLEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ETAT_CONDA:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ETAT_CONDA].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_3_SIG_ETAT_CONDA::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_3_SIG_ETAT_CONDA::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTES_3ETAT_CONDAEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ETAT_CONDA_OUV_AR:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ETAT_CONDA_OUV_AR].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_3_SIG_ETAT_CONDA_OUV_AR::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_3_SIG_ETAT_CONDA_OUV_AR::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTES_3ETAT_CONDA_OUV_AREvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ETAT_CPO_ARD:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ETAT_CPO_ARD].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_2_SIG_ETAT_CPO_ARD::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_2_SIG_ETAT_CPO_ARD::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTES_2ETAT_CPO_ARDEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ETAT_CPO_ARG:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ETAT_CPO_ARG].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_2_SIG_ETAT_CPO_ARG::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_2_SIG_ETAT_CPO_ARG::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTES_2ETAT_CPO_ARGEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ETAT_COFFRE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ETAT_COFFRE].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_2_SIG_ETAT_COFFRE::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_2_SIG_ETAT_COFFRE::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTES_2ETAT_COFFREEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_RP_LOCK_UNLOCK_REM_GEN2:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_RP_LOCK_UNLOCK_REM_GEN2].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_REMOTE_ACTION_REP_SIG_RP_LOCK_UNLOCK_REM_GEN2::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_REMOTE_ACTION_REP_SIG_RP_LOCK_UNLOCK_REM_GEN2::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_REMOTE_ACTION_REPRP_LOCK_UNLOCK_REM_GEN2Event(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_RQ_HFA_BUZZER_ACTIVATION:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_RQ_HFA_BUZZER_ACTIVATION].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_SDCM_REQ_SIG_RQ_HFA_BUZZER_ACTIVATION::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_SDCM_REQ_SIG_RQ_HFA_BUZZER_ACTIVATION::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_SDCM_REQRQ_HFA_BUZZER_ACTIVATIONEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_TURN_LIGHTS_STATUS:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_TURN_LIGHTS_STATUS].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_REMOTE_ACTION_REP_SIG_TURN_LIGHTS_STATUS::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_REMOTE_ACTION_REP_SIG_TURN_LIGHTS_STATUS::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_REMOTE_ACTION_REPTURN_LIGHTS_STATUSEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HORN_STATUS:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_HORN_STATUS].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_REMOTE_ACTION_REP_SIG_HORN_STATUS::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_REMOTE_ACTION_REP_SIG_HORN_STATUS::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_REMOTE_ACTION_REPHORN_STATUSEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_PRECOND_REQ_STATUS:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_PRECOND_REQ_STATUS].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_13_SIG_PRECOND_REQ_STATUS::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_13_SIG_PRECOND_REQ_STATUS::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_13PRECOND_REQ_STATUSEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_LU_1:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MENU_CLIM_PRECOND_LU_1].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_LU_1::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_LU_1::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIMMENU_CLIM_PRECOND_LU_1Event(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_MA_1:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MENU_CLIM_PRECOND_MA_1].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_MA_1::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_MA_1::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIMMENU_CLIM_PRECOND_MA_1Event(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_ME_1:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MENU_CLIM_PRECOND_ME_1].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_ME_1::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_ME_1::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIMMENU_CLIM_PRECOND_ME_1Event(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_JE_1:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MENU_CLIM_PRECOND_JE_1].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIMMENU_CLIM_PRECOND_JE_1Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_VE_1:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MENU_CLIM_PRECOND_VE_1].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_VE_1::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_VE_1::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIMMENU_CLIM_PRECOND_VE_1Event(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_SA_1:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MENU_CLIM_PRECOND_SA_1].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_SA_1::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_SA_1::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIMMENU_CLIM_PRECOND_SA_1Event(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_DI_1:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MENU_CLIM_PRECOND_DI_1].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_DI_1::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_DI_1::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIMMENU_CLIM_PRECOND_DI_1Event(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_LU_2:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MENU_CLIM_PRECOND_LU_2].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_LU_2::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_LU_2::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIMMENU_CLIM_PRECOND_LU_2Event(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_MA_2:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MENU_CLIM_PRECOND_MA_2].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_MA_2::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_MA_2::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIMMENU_CLIM_PRECOND_MA_2Event(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_ME_2:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MENU_CLIM_PRECOND_ME_2].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_ME_2::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_ME_2::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIMMENU_CLIM_PRECOND_ME_2Event(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_JE_2:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MENU_CLIM_PRECOND_JE_2].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_JE_2::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_JE_2::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIMMENU_CLIM_PRECOND_JE_2Event(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_VE_2:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MENU_CLIM_PRECOND_VE_2].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_VE_2::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_VE_2::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIMMENU_CLIM_PRECOND_VE_2Event(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_SA_2:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MENU_CLIM_PRECOND_SA_2].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_SA_2::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_SA_2::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIMMENU_CLIM_PRECOND_SA_2Event(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_DI_2:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MENU_CLIM_PRECOND_DI_2].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_DI_2::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_DI_2::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIMMENU_CLIM_PRECOND_DI_2Event(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_LU_3:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MENU_CLIM_PRECOND_LU_3].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_LU_3::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_LU_3::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIM_2MENU_CLIM_PRECOND_LU_3Event(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_MA_3:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MENU_CLIM_PRECOND_MA_3].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_MA_3::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_MA_3::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIM_2MENU_CLIM_PRECOND_MA_3Event(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_ME_3:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MENU_CLIM_PRECOND_ME_3].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_ME_3::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_ME_3::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIM_2MENU_CLIM_PRECOND_ME_3Event(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_JE_3:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MENU_CLIM_PRECOND_JE_3].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIM_2MENU_CLIM_PRECOND_JE_3Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_VE_3:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MENU_CLIM_PRECOND_VE_3].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_VE_3::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_VE_3::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIM_2MENU_CLIM_PRECOND_VE_3Event(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_SA_3:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MENU_CLIM_PRECOND_SA_3].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_SA_3::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_SA_3::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIM_2MENU_CLIM_PRECOND_SA_3Event(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_DI_3:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MENU_CLIM_PRECOND_DI_3].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_DI_3::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_DI_3::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIM_2MENU_CLIM_PRECOND_DI_3Event(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_LU_4:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MENU_CLIM_PRECOND_LU_4].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_LU_4::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_LU_4::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIM_2MENU_CLIM_PRECOND_LU_4Event(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_MA_4:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MENU_CLIM_PRECOND_MA_4].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_MA_4::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_MA_4::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIM_2MENU_CLIM_PRECOND_MA_4Event(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_ME_4:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MENU_CLIM_PRECOND_ME_4].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_ME_4::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_ME_4::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIM_2MENU_CLIM_PRECOND_ME_4Event(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_JE_4:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MENU_CLIM_PRECOND_JE_4].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIMMENU_CLIM_PRECOND_JE_1Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_VE_4:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MENU_CLIM_PRECOND_VE_4].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_VE_4::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_VE_4::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIM_2MENU_CLIM_PRECOND_VE_4Event(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_SA_4:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MENU_CLIM_PRECOND_SA_4].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_SA_4::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_SA_4::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIM_2MENU_CLIM_PRECOND_SA_4Event(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_DI_4:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MENU_CLIM_PRECOND_DI_4].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_DI_4::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_DI_4::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIM_2MENU_CLIM_PRECOND_DI_4Event(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_H_1:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MENU_CLIM_PRECOND_H_1].enabled == 1)
				{
					auto data = extractFromPayload<uint16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIMMENU_CLIM_PRECOND_H_1Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_H_2:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MENU_CLIM_PRECOND_H_2].enabled == 1)
				{
					auto data = extractFromPayload<uint16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIMMENU_CLIM_PRECOND_H_2Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_H_3:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MENU_CLIM_PRECOND_H_3].enabled == 1)
				{
					auto data = extractFromPayload<uint16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIM_2MENU_CLIM_PRECOND_H_3Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_H_4:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MENU_CLIM_PRECOND_H_4].enabled == 1)
				{
					auto data = extractFromPayload<uint16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIM_2MENU_CLIM_PRECOND_H_4Event(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_ON_1:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MENU_CLIM_PRECOND_ON_1].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_ON_1::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_ON_1::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIMMENU_CLIM_PRECOND_ON_1Event(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_ON_2:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MENU_CLIM_PRECOND_ON_2].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_ON_2::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_ON_2::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIMMENU_CLIM_PRECOND_ON_2Event(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_ON_3:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MENU_CLIM_PRECOND_ON_3].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_ON_3::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_ON_3::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIM_2MENU_CLIM_PRECOND_ON_3Event(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_ON_4:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MENU_CLIM_PRECOND_ON_4].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_ON_4::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_ON_4::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIM_2MENU_CLIM_PRECOND_ON_4Event(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DISPO_ETAT_PRECOND:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DISPO_ETAT_PRECOND].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_SIG_DISPO_ETAT_PRECOND::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_SIG_DISPO_ETAT_PRECOND::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIMDISPO_ETAT_PRECONDEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ETAT_MENU_CLIM_PREC_ASAP:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ETAT_MENU_CLIM_PREC_ASAP].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_SIG_ETAT_MENU_CLIM_PREC_ASAP::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_SIG_ETAT_MENU_CLIM_PREC_ASAP::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIMETAT_MENU_CLIM_PREC_ASAPEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MARCHE_AR_TCUM:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MARCHE_AR_TCUM].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_BCM_412_SIG_MARCHE_AR_TCUM::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_BCM_412_SIG_MARCHE_AR_TCUM::Literal>(data);
					this->fireNTW_NOTIFICATION_BCM_412MARCHE_AR_TCUMEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_REMOTE_IMMO_STATUS:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_REMOTE_IMMO_STATUS].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_REMOTE_ACTION_REP_SIG_REMOTE_IMMO_STATUS::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_REMOTE_ACTION_REP_SIG_REMOTE_IMMO_STATUS::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_REMOTE_ACTION_REPREMOTE_IMMO_STATUSEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_UNITE_CONSO:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_UNITE_CONSO].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PROFILS_SIG_UNITE_CONSO::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PROFILS_SIG_UNITE_CONSO::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PROFILSUNITE_CONSOEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DRV_INFO_BOOT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DRV_INFO_BOOT].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_BCM_412_SIG_DRV_INFO_BOOT::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_BCM_412_SIG_DRV_INFO_BOOT::Literal>(data);
					this->fireNTW_NOTIFICATION_BCM_412DRV_INFO_BOOTEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_RPAS_ACTIVATION_STATUS:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_RPAS_ACTIVATION_STATUS].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_SC_FPAS_RPAS_INFO_BCM_2F1h_SIG_RPAS_ACTIVATION_STATUS::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_SC_FPAS_RPAS_INFO_BCM_2F1h_SIG_RPAS_ACTIVATION_STATUS::Literal>(data);
					this->fireNTW_NOTIFICATION_SC_FPAS_RPAS_INFO_BCM_2F1hRPAS_ACTIVATION_STATUSEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BAR_SECT_LEFT_RPAS:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BAR_SECT_LEFT_RPAS].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_SC_FPAS_RPAS_INFO_BCM_2F1h_SIG_BAR_SECT_LEFT_RPAS::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_SC_FPAS_RPAS_INFO_BCM_2F1h_SIG_BAR_SECT_LEFT_RPAS::Literal>(data);
					this->fireNTW_NOTIFICATION_SC_FPAS_RPAS_INFO_BCM_2F1hBAR_SECT_LEFT_RPASEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BAR_SECT_CENTER_LEFT_RPAS:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BAR_SECT_CENTER_LEFT_RPAS].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_SC_FPAS_RPAS_INFO_BCM_2F1h_SIG_BAR_SECT_CENTER_LEFT_RPAS::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_SC_FPAS_RPAS_INFO_BCM_2F1h_SIG_BAR_SECT_CENTER_LEFT_RPAS::Literal>(data);
					this->fireNTW_NOTIFICATION_SC_FPAS_RPAS_INFO_BCM_2F1hBAR_SECT_CENTER_LEFT_RPASEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BAR_SECT_CENTER_RIGHT_RPAS:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BAR_SECT_CENTER_RIGHT_RPAS].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_SC_FPAS_RPAS_INFO_BCM_2F1h_SIG_BAR_SECT_CENTER_RIGHT_RPAS::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_SC_FPAS_RPAS_INFO_BCM_2F1h_SIG_BAR_SECT_CENTER_RIGHT_RPAS::Literal>(data);
					this->fireNTW_NOTIFICATION_SC_FPAS_RPAS_INFO_BCM_2F1hBAR_SECT_CENTER_RIGHT_RPASEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BAR_SECT_RIGHT_RPAS:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BAR_SECT_RIGHT_RPAS].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_SC_FPAS_RPAS_INFO_BCM_2F1h_SIG_BAR_SECT_RIGHT_RPAS::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_SC_FPAS_RPAS_INFO_BCM_2F1h_SIG_BAR_SECT_RIGHT_RPAS::Literal>(data);
					this->fireNTW_NOTIFICATION_SC_FPAS_RPAS_INFO_BCM_2F1hBAR_SECT_RIGHT_RPASEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_FPAS_ACTIVATION_STATUS:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_FPAS_ACTIVATION_STATUS].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_SC_FPAS_RPAS_INFO_BCM_2F1h_SIG_FPAS_ACTIVATION_STATUS::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_SC_FPAS_RPAS_INFO_BCM_2F1h_SIG_FPAS_ACTIVATION_STATUS::Literal>(data);
					this->fireNTW_NOTIFICATION_SC_FPAS_RPAS_INFO_BCM_2F1hFPAS_ACTIVATION_STATUSEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BAR_SECT_LEFT_FPAS:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BAR_SECT_LEFT_FPAS].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_SC_FPAS_RPAS_INFO_BCM_2F1h_SIG_BAR_SECT_LEFT_FPAS::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_SC_FPAS_RPAS_INFO_BCM_2F1h_SIG_BAR_SECT_LEFT_FPAS::Literal>(data);
					this->fireNTW_NOTIFICATION_SC_FPAS_RPAS_INFO_BCM_2F1hBAR_SECT_LEFT_FPASEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BAR_SECT_CENTER_LEFT_FPAS:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BAR_SECT_CENTER_LEFT_FPAS].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_SC_FPAS_RPAS_INFO_BCM_2F1h_SIG_BAR_SECT_CENTER_LEFT_FPAS::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_SC_FPAS_RPAS_INFO_BCM_2F1h_SIG_BAR_SECT_CENTER_LEFT_FPAS::Literal>(data);
					this->fireNTW_NOTIFICATION_SC_FPAS_RPAS_INFO_BCM_2F1hBAR_SECT_CENTER_LEFT_FPASEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BAR_SECT_CENTER_RIGHT_FPAS:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BAR_SECT_CENTER_RIGHT_FPAS].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_SC_FPAS_RPAS_INFO_BCM_2F1h_SIG_BAR_SECT_CENTER_RIGHT_FPAS::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_SC_FPAS_RPAS_INFO_BCM_2F1h_SIG_BAR_SECT_CENTER_RIGHT_FPAS::Literal>(data);
					this->fireNTW_NOTIFICATION_SC_FPAS_RPAS_INFO_BCM_2F1hBAR_SECT_CENTER_RIGHT_FPASEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BAR_SECT_RIGHT_FPAS:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BAR_SECT_RIGHT_FPAS].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_SC_FPAS_RPAS_INFO_BCM_2F1h_SIG_BAR_SECT_RIGHT_FPAS::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_SC_FPAS_RPAS_INFO_BCM_2F1h_SIG_BAR_SECT_RIGHT_FPAS::Literal>(data);
					this->fireNTW_NOTIFICATION_SC_FPAS_RPAS_INFO_BCM_2F1hBAR_SECT_RIGHT_FPASEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DISPO_UNITES_LANGUE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DISPO_UNITES_LANGUE].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PROFILS_2_SIG_DISPO_UNITES_LANGUE::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PROFILS_2_SIG_DISPO_UNITES_LANGUE::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PROFILS_2DISPO_UNITES_LANGUEEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_TEMP_EAU_MOT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_TEMP_EAU_MOT].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_7TEMP_EAU_MOTEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_CONTACT_FREIN1:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_CONTACT_FREIN1].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_2_SIG_CONTACT_FREIN1::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_2_SIG_CONTACT_FREIN1::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTES_2CONTACT_FREIN1Event(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_REGIME_MOTEUR:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_REGIME_MOTEUR].enabled == 1)
				{
					auto data = extractFromPayload<float>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_DYN_CMMREGIME_MOTEUREvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DMD_REINIT_ALL_PARAM:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DMD_REINIT_ALL_PARAM].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_13_SIG_DMD_REINIT_ALL_PARAM::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_13_SIG_DMD_REINIT_ALL_PARAM::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_13DMD_REINIT_ALL_PARAMEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_SIGN_IVC:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_SIGN_IVC].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_SIG_SIGN_IVC::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_SIG_SIGN_IVC::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRFSIGN_IVCEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_PEM_ESTIM_ELEC_POWER:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_PEM_ESTIM_ELEC_POWER].enabled == 1)
				{
					auto data = extractFromPayload<int16_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_RMS5_VCUPEM_ESTIM_ELEC_POWEREvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ETAT_EMB_COMP:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ETAT_EMB_COMP].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_6_SIG_ETAT_EMB_COMP::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_6_SIG_ETAT_EMB_COMP::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_6ETAT_EMB_COMPEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DYN_SLOPE_VALUE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DYN_SLOPE_VALUE].enabled == 1)
				{
					auto data = extractFromPayload<int8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_10DYN_SLOPE_VALUEEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ALLUM_FLECHE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ALLUM_FLECHE].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_ALLUM_FLECHE::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_ALLUM_FLECHE::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_CMB_SIGNALISATIONALLUM_FLECHEEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_CONSO_MOY_TRAJ:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_CONSO_MOY_TRAJ].enabled == 1)
				{
					auto data = extractFromPayload<float>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_INFOS_ODB_ZEV_2CONSO_MOY_TRAJEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DIST_TRAJINST_TOT_ZEVPCT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DIST_TRAJINST_TOT_ZEVPCT].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_INFOS_HYBRIDE_7DIST_TRAJINST_TOT_ZEVPCTEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ETAT_RESEAU_ELEC:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ETAT_RESEAU_ELEC].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_2_SIG_ETAT_RESEAU_ELEC::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_2_SIG_ETAT_RESEAU_ELEC::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTES_2ETAT_RESEAU_ELECEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ALARM_MONITORING_STATE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ALARM_MONITORING_STATE].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_REMOTE_ACTION_STATUS_SIG_ALARM_MONITORING_STATE::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_REMOTE_ACTION_STATUS_SIG_ALARM_MONITORING_STATE::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_REMOTE_ACTION_STATUSALARM_MONITORING_STATEEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ETAT_MA:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ETAT_MA].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_SIG_ETAT_MA::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_SIG_ETAT_MA::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTESETAT_MAEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_POS_LEVIER_BV_TCU:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_POS_LEVIER_BV_TCU].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_V2_TCUA_349_SIG_POS_LEVIER_BV::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_V2_TCUA_349_SIG_POS_LEVIER_BV::Literal>(data);
					this->fireNTW_NOTIFICATION_V2_TCUA_349POS_LEVIER_BVEvent(sig_val);
				}
			}
			break;
			/*New signal*/
		case rawCanSinal::NTW_RX_SIGNAL_DMD_GAP_VCI:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DMD_GAP_VCI].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_HDC_3_SIG_DMD_GAP_VCI::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_HDC_3_SIG_DMD_GAP_VCI::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_ETAT_HDC_3DMD_GAP_VCIEvent(sig_val);
				}
			}
			break;

		case rawCanSinal::NTW_RX_SIGNAL_DMD_OK_VCI:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DMD_OK_VCI].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_HDC_3_SIG_DMD_OK_VCI::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_HDC_3_SIG_DMD_OK_VCI::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_ETAT_HDC_3DMD_OK_VCIEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DMDP_XVV_ACTIVE_DESACTIVE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DMDP_XVV_ACTIVE_DESACTIVE].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_HDC_3_SIG_DMDP_XVV_ACTIVE_DESACTIVE::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_HDC_3_SIG_DMDP_XVV_ACTIVE_DESACTIVE::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_ETAT_HDC_3DMDP_XVV_ACTIVE_DESACTIVEEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DMDP_XVV_SET_MOINS:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DMDP_XVV_SET_MOINS].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_HDC_3_SIG_DMDP_XVV_SET_MOINS::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_HDC_3_SIG_DMDP_XVV_SET_MOINS::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_ETAT_HDC_3DMDP_XVV_SET_MOINSEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DMDP_XVV_SET_PLUS:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DMDP_XVV_SET_PLUS].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_HDC_3_SIG_DMDP_XVV_SET_PLUS::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_HDC_3_SIG_DMDP_XVV_SET_PLUS::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_ETAT_HDC_3DMDP_XVV_SET_PLUSEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ET_INHIBITION:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ET_INHIBITION].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_INFO_CRASH_SIG_ET_INHIBITION::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_INFO_CRASH_SIG_ET_INHIBITION::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_ETAT_INFO_CRASHET_INHIBITIONEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_RETOURN:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_RETOURN].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_INFO_CRASH_SIG_RETOURN::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_INFO_CRASH_SIG_RETOURN::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_ETAT_INFO_CRASHRETOURNEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DIST_VHL_L_LINE_EXT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DIST_VHL_L_LINE_EXT].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_11DIST_VHL_L_LINE_EXTEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DIST_VHL_R_LINE_EXT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DIST_VHL_R_LINE_EXT].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_11DIST_VHL_R_LINE_EXTEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_SEC_DIST_VHL_L_LINE_EXT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_SEC_DIST_VHL_L_LINE_EXT].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_11SEC_DIST_VHL_L_LINE_EXTEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_SEC_DIST_VHL_R_LINE_EXT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_SEC_DIST_VHL_R_LINE_EXT].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_11SEC_DIST_VHL_R_LINE_EXTEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MODE_ECO:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DMD_GAP_VCI].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_HDC_3_SIG_DMD_GAP_VCI::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_HDC_3_SIG_DMD_GAP_VCI::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_ETAT_HDC_3DMD_GAP_VCIEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HV_BATT_NB_PROBE_TEMP_MAX:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_HV_BATT_NB_PROBE_TEMP_MAX].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_RMS4_VCUHV_BATT_NB_PROBE_TEMP_MAXEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HV_BATT_NB_PROBE_TEMP_MIN:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_HV_BATT_NB_PROBE_TEMP_MIN].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_RMS4_VCUHV_BATT_NB_PROBE_TEMP_MINEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HV_BATT_PROB_TEMP_NUMBER:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_HV_BATT_PROB_TEMP_NUMBER].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_RMS4_VCUHV_BATT_PROB_TEMP_NUMBEREvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HV_BATT_PROB_VOLT_NUMBER:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_HV_BATT_PROB_VOLT_NUMBER].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_RMS4_VCUHV_BATT_PROB_VOLT_NUMBEREvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HV_BATT_TEMP_MIN:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_HV_BATT_TEMP_MIN].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_RMS4_VCUHV_BATT_TEMP_MINEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT1_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT1_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT1_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT10_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT10_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT10_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT100_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT100_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT100_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT101_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT101_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT101_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT102_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT102_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT102_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT103_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT103_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT103_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT104_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT104_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT104_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT105_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT105_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT105_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT106_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT106_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT106_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT107_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT107_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT107_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT108_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT108_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT108_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT11_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT11_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT11_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT12_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT12_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT12_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT13_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT13_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT13_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT14_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT14_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT14_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT15_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT15_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT15_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT16_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT16_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT16_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT17_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT17_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT17_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT18_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT18_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT18_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT19_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT19_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT19_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT2_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT2_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT2_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT20_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT20_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT20_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT21_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT21_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT21_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT22_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT22_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT22_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT23_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT23_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT23_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT24_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT24_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT24_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT25_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT25_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT25_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT26_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT26_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT26_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT27_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT27_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT27_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT28_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT28_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT28_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT29_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT29_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT29_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT3_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT3_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT3_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT30_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT30_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT30_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT31_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT31_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT31_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT32_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT32_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT32_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT33_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT33_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT33_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT34_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT34_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT34_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT35_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT35_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT35_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT36_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT36_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT36_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT37_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT37_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT37_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT38_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT38_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT38_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT39_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT39_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT39_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT4_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT4_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT4_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT40_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT40_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT40_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT41_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT41_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT41_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT42_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT42_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT42_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT43_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT43_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT43_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT44_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT44_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT44_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT45_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT45_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT45_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT46_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT46_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT46_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT47_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT47_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT47_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT48_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT48_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT48_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT49_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT49_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT49_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT5_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT5_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT5_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT50_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT50_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT50_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT51_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT51_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT51_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT52_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT52_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT52_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT53_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT53_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT53_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT54_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT54_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT54_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT55_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT55_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT55_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT56_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT56_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT56_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT57_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT57_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT57_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT58_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT58_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT58_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT59_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT59_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT59_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT6_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT6_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT6_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT60_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT60_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT60_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT61_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT61_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT61_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT62_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT62_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT62_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT63_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT63_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT63_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT64_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT64_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT64_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT65_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT65_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT65_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT66_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT66_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT66_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT67_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT67_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT67_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT68_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT68_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT68_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT69_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT69_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT69_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT7_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT7_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT7_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT70_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT70_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT70_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT71_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT71_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT71_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT72_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT72_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT72_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT73_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT73_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT73_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT74_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT74_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT74_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT75_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT75_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT75_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT76_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT76_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT76_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT77_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT77_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT77_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT78_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT78_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT78_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT79_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT79_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT45_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT8_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT8_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT8_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT80_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT80_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT80_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT81_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT81_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT81_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT82_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT82_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT82_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT83_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT83_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT83_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT84_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT84_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT84_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT85_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT85_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT85_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT86_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT86_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT86_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT87_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT87_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT87_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT88_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT88_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT88_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT89_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT89_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT89_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT9_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT9_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT9_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT90_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT90_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT90_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT91_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT91_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT91_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT92_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT92_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT92_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT93_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT93_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT93_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT94_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT94_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT94_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT95_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT95_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT95_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT96_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT96_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT96_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT97_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT97_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT97_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT98_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT98_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT98_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT99_14B:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_BMS_BATTCELLVOLT99_14B].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_DYN_TBMU334BMS_BATTCELLVOLT99_14BEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DIST:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DIST].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_RAPIDESDISTEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_SECU_VITV:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_SECU_VITV].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_RAPIDES_SIG_SECU_VITV::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_RAPIDES_SIG_SECU_VITV::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_RAPIDESSECU_VITVEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_REGUL_ABR:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_REGUL_ABR].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_IS_DAT_ABR_SIG_REGUL_ABR::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_IS_DAT_ABR_SIG_REGUL_ABR::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_IS_DAT_ABRREGUL_ABREvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HV_BATT_CELL_VOLT_MAX:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_HV_BATT_CELL_VOLT_MAX].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_RMS3_VCUHV_BATT_CELL_VOLT_MAXEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HV_BATT_CELL_VOLT_MIN:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_HV_BATT_CELL_VOLT_MIN].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_RMS3_VCUHV_BATT_CELL_VOLT_MINEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HV_BATT_NB_CELL_VOLT_MAX:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_HV_BATT_NB_CELL_VOLT_MAX].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_RMS3_VCUHV_BATT_NB_CELL_VOLT_MAXEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HV_BATT_NB_CELL_VOLT_MIN:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_HV_BATT_NB_CELL_VOLT_MIN].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_RMS3_VCUHV_BATT_NB_CELL_VOLT_MINEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DOOR_LOCK_STATE_BW:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DOOR_LOCK_STATE_BW].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_18_SIG_DOOR_LOCK_STATE_BW::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_18_SIG_DOOR_LOCK_STATE_BW::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_18DOOR_LOCK_STATE_BWEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DOOR_LOCK_STATE_FD:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DOOR_LOCK_STATE_FD].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_18_SIG_DOOR_LOCK_STATE_FD::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_18_SIG_DOOR_LOCK_STATE_FD::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_18DOOR_LOCK_STATE_FDEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DOOR_LOCK_STATE_FP:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DOOR_LOCK_STATE_FP].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_18_SIG_DOOR_LOCK_STATE_FP::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_18_SIG_DOOR_LOCK_STATE_FP::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_18DOOR_LOCK_STATE_FPEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DOOR_LOCK_STATE_RL:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DOOR_LOCK_STATE_RL].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_18_SIG_DOOR_LOCK_STATE_RL::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_18_SIG_DOOR_LOCK_STATE_RL::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_18DOOR_LOCK_STATE_RLEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DOOR_LOCK_STATE_RR:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DOOR_LOCK_STATE_RR].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_18_SIG_DOOR_LOCK_STATE_RR::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_18_SIG_DOOR_LOCK_STATE_RR::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_18DOOR_LOCK_STATE_RREvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ESPACT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ESPACT].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_ESPACT::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_ESPACT::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_CMB_SIGNALISATIONESPACTEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_FEUX_ABAR:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_FEUX_ABAR].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_FEUX_ABAR::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_FEUX_ABAR::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_CMB_SIGNALISATIONFEUX_ABAREvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_FEUX_ABAV:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_FEUX_ABAV].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_FEUX_ABAV::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_FEUX_ABAV::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_CMB_SIGNALISATIONFEUX_ABAVEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_FEUX_DIURNES:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_FEUX_DIURNES].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_FEUX_DIURNES::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_FEUX_DIURNES::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_CMB_SIGNALISATIONFEUX_DIURNESEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_FRPK:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_FRPK].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_FRPK::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_FRPK::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_CMB_SIGNALISATIONFRPKEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_OUCC:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_OUCC].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_OUCC::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_OUCC::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_CMB_SIGNALISATIONOUCCEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_SERVICE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_SERVICE].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_SERVICE::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_SERVICE::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_CMB_SIGNALISATIONSERVICEEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_STOP:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_STOP].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_STOP::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_STOP::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_CMB_SIGNALISATIONSTOPEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DISPO_ETAT_RECHARGE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DISPO_ETAT_RECHARGE].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_RTAB_SIG_DISPO_ETAT_RECHARGE::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_RTAB_SIG_DISPO_ETAT_RECHARGE::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_RTABDISPO_ETAT_RECHARGEEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ETAT_MENU_RTAB_TYPE_RECH:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ETAT_MENU_RTAB_TYPE_RECH].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_RTAB_SIG_ETAT_MENU_RTAB_TYPE_RECH::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_RTAB_SIG_ETAT_MENU_RTAB_TYPE_RECH::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_RTABETAT_MENU_RTAB_TYPE_RECHEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MENU_RTAB_ENERGY_RECOVER:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MENU_RTAB_ENERGY_RECOVER].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_RTAB_SIG_MENU_RTAB_ENERGY_RECOVER::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_RTAB_SIG_MENU_RTAB_ENERGY_RECOVER::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_RTABMENU_RTAB_ENERGY_RECOVEREvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MENU_RTAB_REC_H_DEBUT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MENU_RTAB_REC_H_DEBUT].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_RTABMENU_RTAB_REC_H_DEBUTEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DMD_ALLUM_AFIL:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DMD_ALLUM_AFIL].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_CDE_COMBINE_TEMOINS_SIG_DMD_ALLUM_AFIL::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_CDE_COMBINE_TEMOINS_SIG_DMD_ALLUM_AFIL::Literal>(data);
					this->fireNTW_NOTIFICATION_CDE_COMBINE_TEMOINSDMD_ALLUM_AFILEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_COUPLE_REEL:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_COUPLE_REEL].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_3COUPLE_REELEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ETAT_CHARGE_BATTERIE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ETAT_CHARGE_BATTERIE].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_4ETAT_CHARGE_BATTERIEEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_PRESSION_MAITRE_CYL:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_PRESSION_MAITRE_CYL].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_4PRESSION_MAITRE_CYLEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_U_BATT_BECB:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_U_BATT_BECB].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_4U_BATT_BECBEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ENT_PUSH_LKA:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ENT_PUSH_LKA].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_COMBINE_3_SIG_ENT_PUSH_LKA::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_COMBINE_3_SIG_ENT_PUSH_LKA::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_ETAT_COMBINE_3ENT_PUSH_LKAEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_REQ_HEATING_STRWHL:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_REQ_HEATING_STRWHL].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_COMBINE_3_SIG_REQ_HEATING_STRWHL::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_COMBINE_3_SIG_REQ_HEATING_STRWHL::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_ETAT_COMBINE_3REQ_HEATING_STRWHLEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_LKA_LEFT_LINE_INFO:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_LKA_LEFT_LINE_INFO].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_ARTIV_ET_HY_SIG_LKA_LEFT_LINE_INFO::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_ARTIV_ET_HY_SIG_LKA_LEFT_LINE_INFO::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_ETAT_ARTIV_ET_HYLKA_LEFT_LINE_INFOEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_LKA_RIGHT_LINE_INFO:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_LKA_RIGHT_LINE_INFO].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_ARTIV_ET_HY_SIG_LKA_RIGHT_LINE_INFO::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_ARTIV_ET_HY_SIG_LKA_RIGHT_LINE_INFO::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_ETAT_ARTIV_ET_HYLKA_RIGHT_LINE_INFOEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HVBAT_CHARGING_STATUS:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_HVBAT_CHARGING_STATUS].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_VCU_CTRL_INPUT_201h_SIG_HVBAT_CHARGING_STATUS::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_VCU_CTRL_INPUT_201h_SIG_HVBAT_CHARGING_STATUS::Literal>(data);
					this->fireNTW_NOTIFICATION_VCU_CTRL_INPUT_201hHVBAT_CHARGING_STATUSEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_LANGUE_VHL_2:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_LANGUE_VHL_2].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PROFILS_2_SIG_LANGUE_VHL_2::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PROFILS_2_SIG_LANGUE_VHL_2::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PROFILS_2LANGUE_VHL_2Event(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_FONCT_ACT_LVV_RVV:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_FONCT_ACT_LVV_RVV].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_ACC_XVV_IHM_ETAT_SIG_FONCT_ACT_LVV_RVV::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ACC_XVV_IHM_ETAT_SIG_FONCT_ACT_LVV_RVV::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_ACC_XVV_IHM_ETATFONCT_ACT_LVV_RVVEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_VIT_CONS_LVV_RVV:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_VIT_CONS_LVV_RVV].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_ACC_XVV_IHM_ETATVIT_CONS_LVV_RVVEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_COMPTEUR_RAZ_GCT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_COMPTEUR_RAZ_GCT].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTES_2COMPTEUR_RAZ_GCTEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_CTX_JDD:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_CTX_JDD].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTES_2CTX_JDDEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ETAT_CPO_COND_REPLI:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ETAT_CPO_COND_REPLI].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_2_SIG_ETAT_CPO_COND_REPLI::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_2_SIG_ETAT_CPO_COND_REPLI::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTES_2ETAT_CPO_COND_REPLIEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ETAT_CPO_LUNETTE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ETAT_CPO_LUNETTE].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_2_SIG_ETAT_CPO_LUNETTE::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_2_SIG_ETAT_CPO_LUNETTE::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTES_2ETAT_CPO_LUNETTEEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ON_REFUSE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ON_REFUSE].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_2_SIG_ON_REFUSE::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_2_SIG_ON_REFUSE::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTES_2ON_REFUSEEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HV_BATT_REAL_CURR_HD:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_HV_BATT_REAL_CURR_HD].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_16HV_BATT_REAL_CURR_HDEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DIST_VHL_TOTAL:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DIST_VHL_TOTAL].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_OBFCM_CMM_1DIST_VHL_TOTALEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_VOL_FUEL_CONSO_TOTAL:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_VOL_FUEL_CONSO_TOTAL].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_HS1_OBFCM_CMM_1VOL_FUEL_CONSO_TOTALEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DISPO_PARAM:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DISPO_PARAM].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PROFILS_SIG_DISPO_PARAM::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PROFILS_SIG_DISPO_PARAM::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PROFILSDISPO_PARAMEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_VIT_A_AFFICHER_ILV:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_VIT_A_AFFICHER_ILV].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_INFO_IHMVIT_A_AFFICHER_ILVEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ETAT_SELECTIVITE_COND:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ETAT_SELECTIVITE_COND].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_3_SIG_ETAT_SELECTIVITE_COND::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_3_SIG_ETAT_SELECTIVITE_COND::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTES_3ETAT_SELECTIVITE_CONDEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_REMOTE_IMMO_RESET:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_REMOTE_IMMO_RESET].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_REMOTE_ACTION_REP_SIG_REMOTE_IMMO_RESET::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_REMOTE_ACTION_REP_SIG_REMOTE_IMMO_RESET::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_REMOTE_ACTION_REPREMOTE_IMMO_RESETEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DRIVER_CAMERA_FAILURE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DRIVER_CAMERA_FAILURE].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_15_SIG_DRIVER_CAMERA_FAILURE::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_15_SIG_DRIVER_CAMERA_FAILURE::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_15DRIVER_CAMERA_FAILUREEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ETAT_GMP_HYB:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ETAT_GMP_HYB].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_15_SIG_ETAT_GMP_HYB::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_15_SIG_ETAT_GMP_HYB::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_15ETAT_GMP_HYBEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_PEM_SPEED_HD:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_PEM_SPEED_HD].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_15PEM_SPEED_HDEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_PILOTAGE_PLAF1_FONC:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_PILOTAGE_PLAF1_FONC].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_15_SIG_PILOTAGE_PLAF1_FONC::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_15_SIG_PILOTAGE_PLAF1_FONC::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_15PILOTAGE_PLAF1_FONCEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_VILL_ROUTE_ET_4POS:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_VILL_ROUTE_ET_4POS].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_15_SIG_VILL_ROUTE_ET_4POS::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_15_SIG_VILL_ROUTE_ET_4POS::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_15VILL_ROUTE_ET_4POSEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_IMMO_EVENT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_IMMO_EVENT].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_REMOTE_ACTION_STATUS_SIG_IMMO_EVENT::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_REMOTE_ACTION_STATUS_SIG_IMMO_EVENT::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_REMOTE_ACTION_STATUSIMMO_EVENTEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_IMOBNREQACPTD:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_IMOBNREQACPTD].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_REMOTE_ACTION_STATUS_SIG_IMOBNREQACPTD::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_REMOTE_ACTION_STATUS_SIG_IMOBNREQACPTD::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_REMOTE_ACTION_STATUSIMOBNREQACPTDEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_KEY_LEARNING_ALARM:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_KEY_LEARNING_ALARM].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_REMOTE_ACTION_STATUS_SIG_KEY_LEARNING_ALARM::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_REMOTE_ACTION_STATUS_SIG_KEY_LEARNING_ALARM::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_REMOTE_ACTION_STATUSKEY_LEARNING_ALARMEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_UNAUTHENTDSTRTG:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_UNAUTHENTDSTRTG].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_REMOTE_ACTION_STATUS_SIG_UNAUTHENTDSTRTG::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_REMOTE_ACTION_STATUS_SIG_UNAUTHENTDSTRTG::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_REMOTE_ACTION_STATUSUNAUTHENTDSTRTGEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_RETOUR_ETAT_PRECOND:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_RETOUR_ETAT_PRECOND].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_SIG_RETOUR_ETAT_PRECOND::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_CLIM_SIG_RETOUR_ETAT_PRECOND::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_CLIMRETOUR_ETAT_PRECONDEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_RAP_BV_ENGAGE_MECA:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_RAP_BV_ENGAGE_MECA].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_6_SIG_RAP_BV_ENGAGE_MECA::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_6_SIG_RAP_BV_ENGAGE_MECA::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_6RAP_BV_ENGAGE_MECAEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_RAP_ENGAGE_CALCULE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_RAP_ENGAGE_CALCULE].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_6_SIG_RAP_ENGAGE_CALCULE::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_6_SIG_RAP_ENGAGE_CALCULE::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_6RAP_ENGAGE_CALCULEEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_S_LVAV:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_S_LVAV].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_6_SIG_S_LVAV::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_6_SIG_S_LVAV::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_6S_LVAVEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ETAT_MT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ETAT_MT].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_4_SIG_ETAT_MT::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_DONNEES_BSI_LENTES_4_SIG_ETAT_MT::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTES_4ETAT_MTEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_KILOMETRAGE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_KILOMETRAGE].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTES_4KILOMETRAGEEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DMDM_RTAB_RECHRG_H_DEBUT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DMDM_RTAB_RECHRG_H_DEBUT].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_INFOS_ODB_ZEVDMDM_RTAB_RECHRG_H_DEBUTEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DMDM_RTAB_TYPE_RECHRG:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DMDM_RTAB_TYPE_RECHRG].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_INFOS_ODB_ZEV_SIG_DMDM_RTAB_TYPE_RECHRG::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_INFOS_ODB_ZEV_SIG_DMDM_RTAB_TYPE_RECHRG::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_INFOS_ODB_ZEVDMDM_RTAB_TYPE_RECHRGEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_P_TEM_LED_BAS_NIV_BATT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_P_TEM_LED_BAS_NIV_BATT].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_ID_CDE_COMBINE_TEMOINS_2_SIG_P_TEM_LED_BAS_NIV_BATT::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_ID_CDE_COMBINE_TEMOINS_2_SIG_P_TEM_LED_BAS_NIV_BATT::Literal>(data);
					this->fireNTW_NOTIFICATION_ID_CDE_COMBINE_TEMOINS_2P_TEM_LED_BAS_NIV_BATTEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_CONSO_TRIP_CFT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_CONSO_TRIP_CFT].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_INFO_IHM_5CONSO_TRIP_CFTEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ACPK_VALIDATION_DEMAND:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ACPK_VALIDATION_DEMAND].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_7_SIG_ACPK_VALIDATION_DEMAND::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_7_SIG_ACPK_VALIDATION_DEMAND::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_7ACPK_VALIDATION_DEMANDEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_AUTO_LOW_BEAM_CMD:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_AUTO_LOW_BEAM_CMD].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_7_SIG_AUTO_LOW_BEAM_CMD::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_7_SIG_AUTO_LOW_BEAM_CMD::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_7AUTO_LOW_BEAM_CMDEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_CDE_CLG_ET_HDC:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_CDE_CLG_ET_HDC].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_7_SIG_CDE_CLG_ET_HDC::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_7_SIG_CDE_CLG_ET_HDC::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_7CDE_CLG_ET_HDCEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_CHMSL_STOP_CMD:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_CHMSL_STOP_CMD].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_7_SIG_CHMSL_STOP_CMD::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_7_SIG_CHMSL_STOP_CMD::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_7CHMSL_STOP_CMDEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DIAG_LB_L:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DIAG_LB_L].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_7_SIG_DIAG_LB_L::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_7_SIG_DIAG_LB_L::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_7DIAG_LB_LEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DIAG_LB_R:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DIAG_LB_R].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_7_SIG_DIAG_LB_R::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_7_SIG_DIAG_LB_R::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_7DIAG_LB_REvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DMD_COMMUT_FEUX:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DMD_COMMUT_FEUX].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_7_SIG_DMD_COMMUT_FEUX::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_7_SIG_DMD_COMMUT_FEUX::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_7DMD_COMMUT_FEUXEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_LEFT_LINE_TYPE_EXT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_LEFT_LINE_TYPE_EXT].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_7_SIG_LEFT_LINE_TYPE_EXT::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_7_SIG_LEFT_LINE_TYPE_EXT::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_7LEFT_LINE_TYPE_EXTEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_OUV_CAPOT_ALE_EVE_US:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_OUV_CAPOT_ALE_EVE_US].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_7_SIG_OUV_CAPOT_ALE_EVE_US::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_7_SIG_OUV_CAPOT_ALE_EVE_US::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_7OUV_CAPOT_ALE_EVE_USEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_POS_LEVIER_P_N:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_POS_LEVIER_P_N].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_7_SIG_POS_LEVIER_P_N::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_7_SIG_POS_LEVIER_P_N::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_7POS_LEVIER_P_NEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_RIGHT_LINE_DETECTION_LKA:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_RIGHT_LINE_DETECTION_LKA].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_7_SIG_RIGHT_LINE_DETECTION_LKA::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_7_SIG_RIGHT_LINE_DETECTION_LKA::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_7RIGHT_LINE_DETECTION_LKAEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_RIGHT_LINE_TYPE_EXT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_RIGHT_LINE_TYPE_EXT].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_7_SIG_RIGHT_LINE_TYPE_EXT::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_7_SIG_RIGHT_LINE_TYPE_EXT::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_7RIGHT_LINE_TYPE_EXTEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_HV_BATT_SOE_HD:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_HV_BATT_SOE_HD].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_14HV_BATT_SOE_HDEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_TEMP_AIR_MOT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_TEMP_AIR_MOT].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_14TEMP_AIR_MOTEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DISTRIBUTION_AVD:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DISTRIBUTION_AVD].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_CLIM_AV_SIG_DISTRIBUTION_AVD::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_ETAT_CLIM_AV_SIG_DISTRIBUTION_AVD::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_ETAT_CLIM_AVDISTRIBUTION_AVDEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DRV_INFO_BONNET:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DRV_INFO_BONNET].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_SC_DRV_INFO_BCM_352h_SIG_DRV_INFO_BONNET::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_SC_DRV_INFO_BCM_352h_SIG_DRV_INFO_BONNET::Literal>(data);
					this->fireNTW_NOTIFICATION_SC_DRV_INFO_BCM_352hDRV_INFO_BONNETEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_AFF_MENU_CLIM_PRECOND:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_AFF_MENU_CLIM_PRECOND].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_CFG_SIG_AFF_MENU_CLIM_PRECOND::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_CFG_SIG_AFF_MENU_CLIM_PRECOND::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_CFGAFF_MENU_CLIM_PRECONDEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_AFF_MENU_RTAB_RECHARGE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_AFF_MENU_RTAB_RECHARGE].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_CFG_SIG_AFF_MENU_RTAB_RECHARGE::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_CFG_SIG_AFF_MENU_RTAB_RECHARGE::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_CFGAFF_MENU_RTAB_RECHARGEEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_RECHARGE_HMI_STATE_EVO:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_RECHARGE_HMI_STATE_EVO].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_INFO_IHM_3_SIG_RECHARGE_HMI_STATE_EVO::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_INFO_IHM_3_SIG_RECHARGE_HMI_STATE_EVO::Literal>(data);
					this->fireNTW_NOTIFICATION_INFO_IHM_3RECHARGE_HMI_STATE_EVOEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_APPEL_PH_ET_HDC:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_APPEL_PH_ET_HDC].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_8_SIG_APPEL_PH_ET_HDC::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_8_SIG_APPEL_PH_ET_HDC::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_8APPEL_PH_ET_HDCEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ETAT_ANTIBR_AR:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ETAT_ANTIBR_AR].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_8_SIG_ETAT_ANTIBR_AR::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_8_SIG_ETAT_ANTIBR_AR::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_8ETAT_ANTIBR_AREvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DMDP_GAV_EJECT_TRAPPE_CARB:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DMDP_GAV_EJECT_TRAPPE_CARB].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_13_SIG_DMDP_GAV_EJECT_TRAPPE_CARB::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_13_SIG_DMDP_GAV_EJECT_TRAPPE_CARB::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_13DMDP_GAV_EJECT_TRAPPE_CARBEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_REM_REAL_TRQ:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_REM_REAL_TRQ].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_13REM_REAL_TRQEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_OTA_UP_TYP:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_OTA_UP_TYP].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_OTA_SIG_OTA_UP_TYP::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_OTA_SIG_OTA_UP_TYP::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_OTAOTA_UP_TYPEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ETAT_FONCT_LVV_RVV:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ETAT_FONCT_LVV_RVV].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_HDC_SIG_ETAT_FONCT_LVV_RVV::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_HDC_SIG_ETAT_FONCT_LVV_RVV::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_HDCETAT_FONCT_LVV_RVVEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_PEM_ENGINE_RPM:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_PEM_ENGINE_RPM].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRFPEM_ENGINE_RPMEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_RECHARGE_HMI_STATE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_RECHARGE_HMI_STATE].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_SIG_RECHARGE_HMI_STATE::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_SIG_RECHARGE_HMI_STATE::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRFRECHARGE_HMI_STATEEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_RTAB_ZEV_RANGE_CHRG_RATE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_RTAB_ZEV_RANGE_CHRG_RATE].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_INFOS_ODB_ZEV_2RTAB_ZEV_RANGE_CHRG_RATEEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ROT_1_CRAN_ESS:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ROT_1_CRAN_ESS].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_9_SIG_ROT_1_CRAN_ESS::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_9_SIG_ROT_1_CRAN_ESS::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_9ROT_1_CRAN_ESSEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ROT_2_CRAN_ESS:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ROT_2_CRAN_ESS].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_9_SIG_ROT_2_CRAN_ESS::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_9_SIG_ROT_2_CRAN_ESS::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_9ROT_2_CRAN_ESSEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_SEC_LEFT_LINE_DETEC_LKA:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_SEC_LEFT_LINE_DETEC_LKA].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_9_SIG_SEC_LEFT_LINE_DETEC_LKA::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_9_SIG_SEC_LEFT_LINE_DETEC_LKA::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_9SEC_LEFT_LINE_DETEC_LKAEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_SEC_LEFT_LINE_TYPE_EXT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_SEC_LEFT_LINE_TYPE_EXT].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_9_SIG_SEC_LEFT_LINE_TYPE_EXT::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_9_SIG_SEC_LEFT_LINE_TYPE_EXT::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_9SEC_LEFT_LINE_TYPE_EXTEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_SEC_RIGHT_LINE_DETEC_LKA:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_SEC_RIGHT_LINE_DETEC_LKA].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_9_SIG_SEC_RIGHT_LINE_DETEC_LKA::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_9_SIG_SEC_RIGHT_LINE_DETEC_LKA::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_9SEC_RIGHT_LINE_DETEC_LKAEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_SEC_RIGHT_LINE_TYPE_EXT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_SEC_RIGHT_LINE_TYPE_EXT].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_9_SIG_SEC_RIGHT_LINE_TYPE_EXT::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_9_SIG_SEC_RIGHT_LINE_TYPE_EXT::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_9SEC_RIGHT_LINE_TYPE_EXTEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DMD_AUTO_DRVRSEATHEATG:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DMD_AUTO_DRVRSEATHEATG].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_12_SIG_DMD_AUTO_DRVRSEATHEATG::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_12_SIG_DMD_AUTO_DRVRSEATHEATG::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_12DMD_AUTO_DRVRSEATHEATGEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DMD_AUTO_PASSSEATHEATG:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DMD_AUTO_PASSSEATHEATG].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_12_SIG_DMD_AUTO_PASSSEATHEATG::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_12_SIG_DMD_AUTO_PASSSEATHEATG::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_12DMD_AUTO_PASSSEATHEATGEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_RVM_FOLDING_LOCAL_RQST:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_RVM_FOLDING_LOCAL_RQST].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_12_SIG_RVM_FOLDING_LOCAL_RQST::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_12_SIG_RVM_FOLDING_LOCAL_RQST::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_12RVM_FOLDING_LOCAL_RQSTEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_TIME_HV_BATT_OVER_CH_PWR:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_TIME_HV_BATT_OVER_CH_PWR].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_DAT_TBMU_494TIME_HV_BATT_OVER_CH_PWREvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_TIME_HV_BATT_OVER_DCH_PWR:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_TIME_HV_BATT_OVER_DCH_PWR].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_DAT_TBMU_494TIME_HV_BATT_OVER_DCH_PWREvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_TOTAL_HV_BATT_NEG_QTY_CURR:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_TOTAL_HV_BATT_NEG_QTY_CURR].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_DAT_TBMU_494TOTAL_HV_BATT_NEG_QTY_CURREvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_AFF_MAINT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_AFF_MAINT].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_INFOS_MAINTENANCE_EV_SIG_AFF_MAINT::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_INFOS_MAINTENANCE_EV_SIG_AFF_MAINT::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_INFOS_MAINTENANCE_EVAFF_MAINTEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_PICTO_CLE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_PICTO_CLE].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_INFOS_MAINTENANCE_EV_SIG_PICTO_CLE::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_INFOS_MAINTENANCE_EV_SIG_PICTO_CLE::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_INFOS_MAINTENANCE_EVPICTO_CLEEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_TYPE_MAINT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_TYPE_MAINT].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_INFOS_MAINTENANCE_EV_SIG_TYPE_MAINT::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_INFOS_MAINTENANCE_EV_SIG_TYPE_MAINT::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_INFOS_MAINTENANCE_EVTYPE_MAINTEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_TYPE_MAINT_2:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_TYPE_MAINT_2].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_INFOS_MAINTENANCE_EV_SIG_TYPE_MAINT_2::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_INFOS_MAINTENANCE_EV_SIG_TYPE_MAINT_2::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_INFOS_MAINTENANCE_EVTYPE_MAINT_2Event(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DMD_AAF:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DMD_AAF].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_10_SIG_DMD_AAF::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_10_SIG_DMD_AAF::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_10DMD_AAFEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ETAT_BV_FREEWHEELING:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ETAT_BV_FREEWHEELING].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_10_SIG_ETAT_BV_FREEWHEELING::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_10_SIG_ETAT_BV_FREEWHEELING::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_10ETAT_BV_FREEWHEELINGEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_LEFT_LINE_DETECTION_LKA:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_LEFT_LINE_DETECTION_LKA].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_10_SIG_LEFT_LINE_DETECTION_LKA::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_10_SIG_LEFT_LINE_DETECTION_LKA::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_10LEFT_LINE_DETECTION_LKAEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_NIV_HUILE_MOT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_NIV_HUILE_MOT].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_10NIV_HUILE_MOTEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_VILL_ROUTE_ET_HDC:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_VILL_ROUTE_ET_HDC].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_10_SIG_VILL_ROUTE_ET_HDC::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_CDE_BSRF_10_SIG_VILL_ROUTE_ET_HDC::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_CDE_BSRF_10VILL_ROUTE_ET_HDCEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_VOLONTE_COND:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_VOLONTE_COND].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_DYN_CMMVOLONTE_CONDEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_TIME_HV_BATT_HIGH_TEMP_HIGH_SOC:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_TIME_HV_BATT_HIGH_TEMP_HIGH_SOC].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_DAT_TBMU_434TIME_HV_BATT_HIGH_TEMP_HIGH_SOCEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_TIME_HV_BATT_HIGH_TEMP_LOW_SOC:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_TIME_HV_BATT_HIGH_TEMP_LOW_SOC].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_DAT_TBMU_434TIME_HV_BATT_HIGH_TEMP_LOW_SOCEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_TIME_HV_BATT_HIGH_VOLTAGE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_TIME_HV_BATT_HIGH_VOLTAGE].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_DAT_TBMU_434TIME_HV_BATT_HIGH_VOLTAGEEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_TOTAL_HV_BATT_NEG_QTY_CURR_PLUG:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_TOTAL_HV_BATT_NEG_QTY_CURR_PLUG].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_DAT_TBMU_434TOTAL_HV_BATT_NEG_QTY_CURR_PLUGEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DC_CHARGE_RELAY_ACTUATION_COUNT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DC_CHARGE_RELAY_ACTUATION_COUNT].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_DAT_TBMU_454DC_CHARGE_RELAY_ACTUATION_COUNTEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_MAIN_RELAY_ACTUATION_COUNTER:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_MAIN_RELAY_ACTUATION_COUNTER].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_DAT_TBMU_454MAIN_RELAY_ACTUATION_COUNTEREvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_TIME_HV_BATT_OVER_TEMPERATURE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_TIME_HV_BATT_OVER_TEMPERATURE].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_DAT_TBMU_454TIME_HV_BATT_OVER_TEMPERATUREEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_TOTAL_HV_BATT_POS_QTY_CURR:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_TOTAL_HV_BATT_POS_QTY_CURR].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_DAT_TBMU_454TOTAL_HV_BATT_POS_QTY_CURREvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_TOTAL_HV_BATT_POSITIVE_ENERGY:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_TOTAL_HV_BATT_POSITIVE_ENERGY].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					this->fireNTW_NOTIFICATION_HS3_DAT_TBMU_494TOTAL_HV_BATT_POSITIVE_ENERGYEvent(data);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_Flag_BattEnergy_Extd:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_Flag_BattEnergy_Extd].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_RMS6_VCU_543_SIG_Flag_BattEnergy_Extd::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_RMS6_VCU_543_SIG_Flag_BattEnergy_Extd::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_RMS6_VCU_543Flag_BattEnergy_ExtdEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_DMD_ALLUMAGE_FA:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_DMD_ALLUMAGE_FA].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_CDE_COMBINE_TEMOINS_SIG_DMD_ALLUMAGE_FA::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_CDE_COMBINE_TEMOINS_SIG_DMD_ALLUMAGE_FA::Literal>(data);
					this->fireNTW_NOTIFICATION_CDE_COMBINE_TEMOINSDMD_ALLUMAGE_FAEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_PRES_PRIVACY_MODE:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_PRES_PRIVACY_MODE].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_CFG_SIG_PRES_PRIVACY_MODE::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_CFG_SIG_PRES_PRIVACY_MODE::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_CFGPRES_PRIVACY_MODEEvent(sig_val);
				}
			}
			break;
		case rawCanSinal::NTW_RX_SIGNAL_ETAT_MENU_CHARGE_LIMIT:
			{
				if (C_RX_Signals::m_table[NTW_RX_SIGNAL_ETAT_MENU_CHARGE_LIMIT].enabled == 1)
				{
					auto data = extractFromPayload<uint8_t>(payload, 0);
					NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_RTAB_SIG_ETAT_MENU_CHARGE_LIMIT::Literal sig_val = static_cast<NetworkManager::NetworkTypes::t_s_MSG_HS3_BSI_INF_PRG_RTAB_SIG_ETAT_MENU_CHARGE_LIMIT::Literal>(data);
					this->fireNTW_NOTIFICATION_HS3_BSI_INF_PRG_RTABETAT_MENU_CHARGE_LIMITEvent(sig_val);
				}
			}
			break;
		default:
			{
				break;
			}
	}
}

void C_COMMONAPI_SERVER_NetworkAPI_IMP::evaluate_NTW_COMM_Receive_Signal(::NetworkManager::NetworkTypes::NTW_RXSGN_Key _pSignalKey, std::vector<uint8_t> &pData, uint32_t &pDataSize, ::NetworkManager::NetworkTypes::NTW_COMM_Signal_Status &pStatus)
{
	C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal pSignalKey = m_ctrl->getCommonapiClient().RX_Signal_Mapping((NetworkManager::NetworkTypes::NTW_RXSGN_Key)_pSignalKey);

	//ClassLog(DLT_LOG_INFO) << "evaluate_NTW_COMM_Receive_Signal , received signal key " << _pSignalKey << C_DLT_LOG::endl;
	//ClassLog(DLT_LOG_INFO) << "evaluate_NTW_COMM_Receive_Signal , signal Key after conversion " << pSignalKey << C_DLT_LOG::endl;
	if (pSignalKey < C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_NUMBER)
	{
		pData = C_RX_Signals::m_table[pSignalKey].data;
		pDataSize = pData.size();
		pStatus = static_cast<NetworkManager::NetworkTypes::NTW_COMM_Signal_Status::Literal>(C_RX_Signals::m_table[pSignalKey].valid);
	}
	else
	{
		ClassLog(DLT_LOG_INFO) << "Invalid RX Signal" << C_DLT_LOG::endl;
	}
}

void C_COMMONAPI_SERVER_NetworkAPI_IMP::NTW_COMM_Receive_Signal(const std::shared_ptr<CommonAPI::ClientId> _client, ::NetworkManager::NetworkTypes::NTW_RXSGN_Key _pSignalKey, NTW_COMM_Receive_SignalReply_t _reply)
{
	ClassLog(DLT_LOG_INFO) << "NTW_COMM_Receive_Signal " << C_DLT_LOG::endl;
	(void)_client;
	std::vector<uint8_t> pData = {};
	uint32_t pDataSize = 0ul;
	::NetworkManager::NetworkTypes::NTW_COMM_Signal_Status pStatus = ::NetworkManager::NetworkTypes::NTW_COMM_Signal_Status::NTW_COMM_NotValid;
	evaluate_NTW_COMM_Receive_Signal(_pSignalKey, pData, pDataSize, pStatus);
	_reply(pData, pDataSize, pStatus);
}

void C_COMMONAPI_SERVER_NetworkAPI_IMP::evaluate_NTW_COMM_Receive_Signal_List(std::vector<::NetworkManager::NetworkTypes::NTW_RXSGN_Key> pSignalKeys, std::vector<NetworkManager::NetworkTypes::t_s_NTW_Signal> &signalList)
{
	std::vector<rawCanSinal> _pSignalKeys;
	for (int i = 0; i < pSignalKeys.size(); i++)
	{
		//ClassLog(DLT_LOG_INFO) << "evaluate_NTW_COMM_Receive_Signal_List , received signal key " << pSignalKeys[i] << C_DLT_LOG::endl;
		rawCanSinal rx_result = m_ctrl->getCommonapiClient().RX_Signal_Mapping((NetworkManager::NetworkTypes::NTW_RXSGN_Key)pSignalKeys[i]);
		//ClassLog(DLT_LOG_INFO) << "evaluate_NTW_COMM_Receive_Signal_List , signal Key after conversion " << rx_result << C_DLT_LOG::endl;
		_pSignalKeys.push_back(rx_result);
	}
	ClassLog(DLT_LOG_INFO) << "evaluate_NTW_COMM_Receive_Signal_List, signalKeysSize " << _pSignalKeys.size() << C_DLT_LOG::endl;
	std::vector<uint8_t> _pData;
	for (int i = 0; i < _pSignalKeys.size(); i++)
	{
		NetworkManager::NetworkTypes::t_s_NTW_Signal signal;
		if (_pSignalKeys[i] < rawCanSinal::NTW_RX_SIGNAL_NUMBER)
		{
			//ClassLog(DLT_LOG_INFO) << "evaluate_NTW_COMM_Receive_Signal_List , forming output, Key =  " << _pSignalKeys[i] << C_DLT_LOG::endl;
			_pData = C_RX_Signals::m_table[_pSignalKeys[i]].data;
			signal.setPSignalKey(pSignalKeys[i]);
			signal.setData(_pData);
			signal.setDataSize(_pData.size());
			signal.setPStatus(static_cast<NetworkManager::NetworkTypes::NTW_COMM_Signal_Status::Literal>(C_RX_Signals::m_table[_pSignalKeys[i]].valid));
			signalList.push_back(signal);
		}
		else
		{
			ClassLog(DLT_LOG_INFO) << "Invalid RX Signal" << C_DLT_LOG::endl;
			// signal.setPStatus(NetworkManager::NetworkTypes::NTW_COMM_Signal_Status::Literal::NTW_COMM_NotValid);
			// signalList.push_back(signal);
		}
	}
	for (unsigned j = 0; j < signalList.size(); j++)
	{
		ClassLog(DLT_LOG_INFO) << "evaluate_NTW_COMM_Receive_Signal_List , signalList Key =  " << signalList[j].getPSignalKey() << "signalList DataSize = " << signalList[j].getDataSize() << " signalList Status = " << signalList[j].getPStatus() << C_DLT_LOG::endl;

		std::vector<uint8_t> tmpData = signalList[j].getData();
		/*for (unsigned k = 0; k < tmpData.size(); k++)
		{
			ClassLog(DLT_LOG_INFO) << "evaluate_NTW_COMM_Receive_Signal_List , signalList Data =  " << tmpData[k] << C_DLT_LOG::endl;
		}*/
	}
}

void C_COMMONAPI_SERVER_NetworkAPI_IMP::NTW_COMM_Receive_Signal_List(const std::shared_ptr<CommonAPI::ClientId> _client, std::vector<::NetworkManager::NetworkTypes::NTW_RXSGN_Key> pSignalKeys, NTW_COMM_Receive_Signal_ListReply_t _reply)
{
	ClassLog(DLT_LOG_INFO) << "NTW_COMM_Receive_Signal_List " << C_DLT_LOG::endl;
	(void)_client;
	std::vector<NetworkManager::NetworkTypes::t_s_NTW_Signal> signalList;
	evaluate_NTW_COMM_Receive_Signal_List(pSignalKeys, signalList);
	//ClassLog(DLT_LOG_INFO) << "Method Response NTW_COMM_Receive_Signal_List" << C_DLT_LOG::endl;
	_reply(signalList);
}

void C_COMMONAPI_SERVER_NetworkAPI_IMP::NTW_COMM_Send_Signal(const std::shared_ptr<CommonAPI::ClientId> _client, ::NetworkManager::NetworkTypes::NTW_TXSGN_Key pSignalKey, std::vector<uint8_t> _pData, uint32_t _pDataSize, NTW_COMM_Send_SignalReply_t _reply)
{
	ClassLog(DLT_LOG_INFO) << "NTW_COMM_Send_Signal " << C_DLT_LOG::endl;
	(void)_client;
	C_COMMONAPI_CLIENT_IMP::iviCanDatasend _signalKey = m_ctrl->getCommonapiClient().TX_Signal_Mapping((NetworkManager::NetworkTypes::NTW_TXSGN_Key)pSignalKey);
	if (_signalKey < C_COMMONAPI_CLIENT_IMP::iviCanDatasend::NTW_TX_SIGNAL_NUMBER)
	{
		m_ctrl->getCommonapiClient().sendSignal(_signalKey, _pData, _pDataSize);
	}
	else
	{
		ClassLog(DLT_LOG_INFO) << "Invalid TX Signal" << C_DLT_LOG::endl;
	}
	_reply();
}

void C_COMMONAPI_SERVER_NetworkAPI_IMP::NTW_COMM_Send_Signal_List(const std::shared_ptr<CommonAPI::ClientId> _client, std::vector<::NetworkManager::NetworkTypes::t_s_NTW_Signal> _pSignals, NTW_COMM_Send_Signal_ListReply_t _reply)
{
	ClassLog(DLT_LOG_INFO) << "NTW_COMM_Send_Signal_List" << C_DLT_LOG::endl;
	(void)_client;
	for (int i = 0; i < _pSignals.size(); i++)
	{
		NetworkManager::NetworkTypes::NTW_TXSGN_Key origKey = static_cast<NetworkManager::NetworkTypes::NTW_TXSGN_Key::Literal>(_pSignals[i].getPSignalKey());
		C_COMMONAPI_CLIENT_IMP::iviCanDatasend tx_result = m_ctrl->getCommonapiClient().TX_Signal_Mapping(origKey);
		if (tx_result < C_COMMONAPI_CLIENT_IMP::iviCanDatasend::NTW_TX_SIGNAL_NUMBER)
		{
			_pSignals[i].setPSignalKey(tx_result);
		}
		else
		{
			ClassLog(DLT_LOG_INFO) << "Invalid TX Signal" << C_DLT_LOG::endl;
		}
	}
	m_ctrl->getCommonapiClient().sendcandata(_pSignals);
	_reply();
}


void C_COMMONAPI_SERVER_NetworkAPI_IMP::NTW_COMM_StayActive(const std::shared_ptr<CommonAPI::ClientId> _client, bool _pStayActive, std::string _pClientName, NTW_COMM_StayActiveReply_t _reply) 
{
    (void)_client;        
    (void)_pClientName;
	uint8_t stayActive = 0;
	CommonAPI::CallStatus _internalCallStatus;
	ClassLog(DLT_LOG_INFO) << "NTW_COMM_StayActive " << _pStayActive << C_DLT_LOG::endl;

	if(_pStayActive)
	{
		stayActive = 1;
	}
	m_ctrl->getCommonapiClient().getSOC_NTW_APIProxy()->SendEvent_NTW_COMM_StayActive(stayActive, _internalCallStatus);
    _reply();
}

void C_COMMONAPI_SERVER_NetworkAPI_IMP::evaluate_NTW_COMM_Register_Signal(std::vector<::NetworkManager::NetworkTypes::NTW_RXSGN_Key> _pSignalKeys)
{
	ClassLog(DLT_LOG_INFO) << "evaluate_NTW_COMM_Register_Signal " << C_DLT_LOG::endl;
	for (NetworkManager::NetworkTypes::NTW_RXSGN_Key lKey : _pSignalKeys)
	{
		rawCanSinal realkey = m_ctrl->getCommonapiClient().RX_Signal_Mapping(lKey);
		if (realkey >= 0 && realkey < rawCanSinal::NTW_RX_SIGNAL_NUMBER)
		{
			C_RX_Signals::m_table[realkey].enabled = 1;
			//ClassLog(DLT_LOG_INFO) << __PRETTY_FUNCTION__ << " Key : " << (int)realkey << C_DLT_LOG::endl;
		}
	}
}

void C_COMMONAPI_SERVER_NetworkAPI_IMP::NTW_COMM_Register_Signal(const std::shared_ptr<CommonAPI::ClientId> _client,
		std::vector<::NetworkManager::NetworkTypes::NTW_RXSGN_Key> _pSignalKeys,
		NTW_COMM_Register_SignalReply_t _reply)
{
	ClassLog(DLT_LOG_INFO) << "NTW_COMM_Register_Signal " << C_DLT_LOG::endl;
	(void)_client;
	evaluate_NTW_COMM_Register_Signal(_pSignalKeys);
	//ClassLog(DLT_LOG_INFO) << "Method Response NTW_COMM_Register_Signal" << C_DLT_LOG::endl;
	_reply();
}

void C_COMMONAPI_SERVER_NetworkAPI_IMP::NTW_COMM_UnRegister_Signal(const std::shared_ptr<CommonAPI::ClientId> _client,
		std::vector<::NetworkManager::NetworkTypes::NTW_RXSGN_Key> _pSignalKeys, NTW_COMM_UnRegister_SignalReply_t _reply)
{
	ClassLog(DLT_LOG_INFO) << "NTW_COMM_UnRegister_Signal " << C_DLT_LOG::endl;
	(void)_client;
	evaluate_NTW_COMM_UnRegister_Signal(_pSignalKeys);
	//ClassLog(DLT_LOG_INFO) << "Method Response NTW_COMM_UnRegister_Signal" << C_DLT_LOG::endl;
	_reply();
}

void C_COMMONAPI_SERVER_NetworkAPI_IMP::evaluate_NTW_COMM_UnRegister_Signal(std::vector<::NetworkManager::NetworkTypes::NTW_RXSGN_Key> _pSignalKeys)
{
	ClassLog(DLT_LOG_INFO) << "evaluate_NTW_COMM_UnRegister_Signal " << C_DLT_LOG::endl;
	for (NetworkManager::NetworkTypes::NTW_RXSGN_Key lKey : _pSignalKeys)
	{
		rawCanSinal realkey = m_ctrl->getCommonapiClient().RX_Signal_Mapping(lKey);
		if (realkey >= 0 && realkey < rawCanSinal::NTW_RX_SIGNAL_NUMBER)
		{
			C_RX_Signals::m_table[realkey].enabled = 0;
			//ClassLog(DLT_LOG_INFO) << __PRETTY_FUNCTION__ << " Key : " << (int)realkey << C_DLT_LOG::endl;
		}
	}
}
