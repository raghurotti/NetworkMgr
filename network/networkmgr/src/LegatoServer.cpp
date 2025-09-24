/*
 * LegatoServer.cpp
 */

#include "LegatoServer.h"
#include "C_CONTROLLER_IMP.h"


le_event_Id_t LegatoServer::gEvtId_Princip_Sev = NULL;
le_event_Id_t LegatoServer::gEvtId_Ecall_Crash = NULL;
le_event_Id_t LegatoServer::gEvtId_Crash_Max_Delta_VX = NULL;
le_event_Id_t LegatoServer::gEvtId_Crash_Max_Delta_VY = NULL;
le_event_Id_t LegatoServer::gEvtId_Crash_Max_Delta_V_RANGE = NULL;
le_event_Id_t LegatoServer::gEvtId_Fault_Puls_Cnt_FL = NULL;
le_event_Id_t LegatoServer::gEvtId_Fault_Puls_Cnt_FR = NULL;
le_event_Id_t LegatoServer::gEvtId_Fault_Puls_Cnt_RL = NULL;
le_event_Id_t LegatoServer::gEvtId_Fault_Puls_Cnt_RR = NULL;
le_event_Id_t LegatoServer::gEvtId_Puls_Cnt_Wheel_FL = NULL;
le_event_Id_t LegatoServer::gEvtId_Puls_Cnt_Wheel_FR = NULL;
le_event_Id_t LegatoServer::gEvtId_Puls_Cnt_Wheel_RL = NULL;
le_event_Id_t LegatoServer::gEvtId_Puls_Cnt_Wheel_RR = NULL;
le_event_Id_t LegatoServer::gEvtId_KM_Total = NULL;
le_event_Id_t LegatoServer::gEvtId_ETAT_MA = NULL;
le_event_Id_t LegatoServer::gEvtId_VDS_1 = NULL;
le_event_Id_t LegatoServer::gEvtId_VDS_2 = NULL;
le_event_Id_t LegatoServer::gEvtId_VDS_3 = NULL;
le_event_Id_t LegatoServer::gEvtId_VDS_4 = NULL;
le_event_Id_t LegatoServer::gEvtId_VDS_5 = NULL;
le_event_Id_t LegatoServer::gEvtId_VDS_6 = NULL;
le_event_Id_t LegatoServer::gEvtId_Bouc_Ceint_AR2D = NULL;
le_event_Id_t LegatoServer::gEvtId_Bouc_Ceint_AR2G = NULL;
le_event_Id_t LegatoServer::gEvtId_Bouc_Ceint_AR2MIL = NULL;
le_event_Id_t LegatoServer::gEvtId_Bouc_Ceint_COND = NULL;
le_event_Id_t LegatoServer::gEvtId_Bouc_Ceint_PASS = NULL;
le_event_Id_t LegatoServer::gEvtId_Bouc_Ceint_AR3D = NULL;
le_event_Id_t LegatoServer::gEvtId_Bouc_Ceint_AR3G = NULL;
le_event_Id_t LegatoServer::gEvtId_Bouc_Ceint_AVMIL = NULL;
le_event_Id_t LegatoServer::gEvtId_442hKEY_POS = NULL;
le_event_Id_t LegatoServer::gEvtId_Synchronize_ChangeHandler = NULL;
le_event_Id_t LegatoServer::gEvtId_SynchronizedHandler = NULL;

uint8_t LegatoServer::m_sync = 0;


LegatoServer::LegatoServer(C_CONTROLLER_IMP* p_ctrl) :
		m_ctrl(p_ctrl) 
{

}

LegatoServer::~LegatoServer() {

}

void LegatoServer::broadcast_Synchronize_ChangeHandler_Event(bool payload)
{
	LE_INFO("broadcastSynchronizeChangeHandlerEvent");
    uint8_t sync;

    if(payload == true)
    {
        sync = 1;
    }
    else 
        sync = 0;

    if (gEvtId_Synchronize_ChangeHandler == NULL)
    {
        LE_INFO("broadcastSLIEvent: gEvtId_Synchronize_ChangeHandler is NULL");
        return;
    }

	le_event_Report(gEvtId_Synchronize_ChangeHandler, &sync, sizeof(sync));
}

void LegatoServer::broadcast_SynchronizedHandler_Event()
{
	LE_INFO("broadcastSynchronizedHandlerEvent");
    uint8_t sync = 1;

    if (gEvtId_SynchronizedHandler == NULL)
    {
        LE_INFO("broadcastSLIEvent: gEvtId_SynchronizedHandler is NULL");
        return;
    }
    
	le_event_Report(gEvtId_SynchronizedHandler, &sync, sizeof(sync));
}


void LegatoServer::broadcastSLIEvent(std::vector<uint8_t> payload)
{
	LE_INFO("broadcastSLIEvent");
    if (gEvtId_Princip_Sev == NULL)
    {
        LE_INFO("broadcastSLIEvent: gEvtId_Princip_Sev is NULL");
        return;
    }
    if(payload.size() == 0)
    {
        LE_INFO("broadcastSLIEvent: payload size is 0");
        return;
    }
	le_event_Report(gEvtId_Princip_Sev, payload.data(), payload.size());
}

/*New Changes */

void LegatoServer::broadcastEcallCrashEvent(std::vector<uint8_t> payload)
{
	LE_INFO("broadcastEcallCrashEvent");
    if (gEvtId_Ecall_Crash == NULL)
    {
        LE_INFO("broadcastSLIEvent: gEvtId_Ecall_Crash is NULL");
        return;
    }
    if(payload.size() == 0)
    {
        LE_INFO("gEvtId_Ecall_Crash: payload size is 0");
        return;
    }
	le_event_Report(gEvtId_Ecall_Crash, payload.data(), payload.size());
}

void LegatoServer::broadcastCrash_MAX_Delta_VXEvent(std::vector<uint8_t> payload)
{
	LE_INFO("broadcastCrash_MAX_Delta_VXEvent");
    if (gEvtId_Crash_Max_Delta_VX == NULL)
    {
        LE_INFO("broadcastCrash_MAX_Delta_VXEvent: gEvtId_Crash_Max_Delta_VX is NULL");
        return;
    }
    if(payload.size() == 0)
    {
        LE_INFO("broadcastCrash_MAX_Delta_VXEvent: payload size is 0");
        return;
    }
	le_event_Report(gEvtId_Crash_Max_Delta_VX, payload.data(), payload.size());
}


void LegatoServer::broadcastCrash_MAX_Delta_VYEvent(std::vector<uint8_t> payload)
{
	LE_INFO("broadcastCrash_MAX_Delta_VYEvent");
    if (gEvtId_Crash_Max_Delta_VY == NULL)
    {
        LE_INFO("broadcastCrash_MAX_Delta_VYEvent: gEvtId_Crash_Max_Delta_VY is NULL");
        return;
    }
    if(payload.size() == 0)
    {
        LE_INFO("broadcastCrash_MAX_Delta_VYEvent: payload size is 0");
        return;
    }
	le_event_Report(gEvtId_Crash_Max_Delta_VY, payload.data(), payload.size());
}

void LegatoServer::broadcastCrash_MAX_Delta_V_RANGEEvent(std::vector<uint8_t> payload)
{
	LE_INFO("broadcastCrash_MAX_Delta_V_RANGEEvent");
    if (gEvtId_Crash_Max_Delta_V_RANGE == NULL)
    {
        LE_INFO("broadcastCrash_MAX_Delta_V_RANGEEvent: gEvtId_Crash_Max_Delta_V_RANGE is NULL");
        return;
    }
    if(payload.size() == 0)
    {
        LE_INFO("broadcastCrash_MAX_Delta_V_RANGEEvent: payload size is 0");
        return;
    }
	le_event_Report(gEvtId_Crash_Max_Delta_V_RANGE, payload.data(), payload.size());
}   

void LegatoServer::broadcastFault_Puls_Cnt_FLEvent(std::vector<uint8_t> payload)
{
	LE_INFO("broadcastFault_Puls_Cnt_FLEvent");
    if (gEvtId_Fault_Puls_Cnt_FL == NULL)
    {
        LE_INFO("broadcastFault_Puls_Cnt_FLEvent: gEvtId_Fault_Puls_Cnt_FL is NULL");
        return;
    }
    if(payload.size() == 0)
    {
        LE_INFO("broadcastFault_Puls_Cnt_FLEvent: payload size is 0");
        return;
    }
	le_event_Report(gEvtId_Fault_Puls_Cnt_FL, payload.data(), payload.size());
}

void LegatoServer::broadcastFault_Puls_Cnt_FREvent(std::vector<uint8_t> payload)
{
	LE_INFO("broadcastFault_Puls_Cnt_FREvent");
    if (gEvtId_Fault_Puls_Cnt_FR == NULL)
    {
        LE_INFO("broadcastFault_Puls_Cnt_FREvent: gEvtId_Fault_Puls_Cnt_FR is NULL");
        return;
    }
    if(payload.size() == 0)
    {
        LE_INFO("broadcastFault_Puls_Cnt_FREvent: payload size is 0");
        return;
    }
	le_event_Report(gEvtId_Fault_Puls_Cnt_FR, payload.data(), payload.size());
}

void LegatoServer::broadcastFault_Puls_Cnt_RLEvent(std::vector<uint8_t> payload)
{
	LE_INFO("broadcastFault_Puls_Cnt_RLEvent");
    if (gEvtId_Fault_Puls_Cnt_RL == NULL)
    {
        LE_INFO("broadcastFault_Puls_Cnt_RLEvent: gEvtId_Fault_Puls_Cnt_RL is NULL");
        return;
    }
    if(payload.size() == 0)
    {
        LE_INFO("broadcastFault_Puls_Cnt_RLEvent: payload size is 0");
        return;
    }
	le_event_Report(gEvtId_Fault_Puls_Cnt_RL, payload.data(), payload.size());
}

void LegatoServer::broadcastFault_Puls_Cnt_RREvent(std::vector<uint8_t> payload)
{
	LE_INFO("broadcastFault_Puls_Cnt_RREvent");
    if (gEvtId_Fault_Puls_Cnt_RR == NULL)
    {
        LE_INFO("broadcastFault_Puls_Cnt_RREvent: gEvtId_Fault_Puls_Cnt_RR is NULL");
        return;
    }
    if(payload.size() == 0)
    {
        LE_INFO("broadcastFault_Puls_Cnt_RREvent: payload size is 0");
        return;
    }
	le_event_Report(gEvtId_Fault_Puls_Cnt_RR, payload.data(), payload.size());
}

void LegatoServer::broadcastPuls_Cnt_Wheel_FLEvent(std::vector<uint8_t> payload)
{
	LE_INFO("broadcastPuls_Cnt_Wheel_FLEvent");
    if (gEvtId_Puls_Cnt_Wheel_FL == NULL)
    {
        LE_INFO("broadcastPuls_Cnt_Wheel_FLEvent: gEvtId_Puls_Cnt_Wheel_FL is NULL");
        return;
    }
    if(payload.size() == 0)
    {
        LE_INFO("broadcastPuls_Cnt_Wheel_FLEvent: payload size is 0");
        return;
    }
	le_event_Report(gEvtId_Puls_Cnt_Wheel_FL, payload.data(), payload.size());
}

void LegatoServer::broadcastPuls_Cnt_Wheel_FREvent(std::vector<uint8_t> payload)
{
	LE_INFO("broadcastPuls_Cnt_Wheel_FREvent");
    if (gEvtId_Puls_Cnt_Wheel_FR == NULL)
    {
        LE_INFO("broadcastPuls_Cnt_Wheel_FREvent: gEvtId_Puls_Cnt_Wheel_FR is NULL");
        return;
    }
    if(payload.size() == 0)
    {
        LE_INFO("broadcastPuls_Cnt_Wheel_FREvent: payload size is 0");
        return;
    }
	le_event_Report(gEvtId_Puls_Cnt_Wheel_FR, payload.data(), payload.size());
}

void LegatoServer::broadcastPuls_Cnt_Wheel_RLEvent(std::vector<uint8_t> payload)
{
	LE_INFO("broadcastPuls_Cnt_Wheel_RLEvent");
    if (gEvtId_Puls_Cnt_Wheel_RL == NULL)
    {
        LE_INFO("broadcastPuls_Cnt_Wheel_RLEvent: gEvtId_Puls_Cnt_Wheel_RL is NULL");
        return;
    }
    if(payload.size() == 0)
    {
        LE_INFO("broadcastPuls_Cnt_Wheel_RLEvent: payload size is 0");
        return;
    }
	le_event_Report(gEvtId_Puls_Cnt_Wheel_RL, payload.data(), payload.size());
}

void LegatoServer::broadcastPuls_Cnt_Wheel_RREvent(std::vector<uint8_t> payload)
{
	LE_INFO("broadcastPuls_Cnt_Wheel_RREvent");
    if (gEvtId_Puls_Cnt_Wheel_RR == NULL)
    {
        LE_INFO("broadcastPuls_Cnt_Wheel_RREvent: gEvtId_Puls_Cnt_Wheel_RR is NULL");
        return;
    }
    if(payload.size() == 0)
    {
        LE_INFO("broadcastPuls_Cnt_Wheel_RREvent: payload size is 0");
        return;
    }
	le_event_Report(gEvtId_Puls_Cnt_Wheel_RR, payload.data(), payload.size());
}

void LegatoServer::broadcastKM_TotalEvent(std::vector<uint8_t> payload)
{
	LE_INFO("broadcastKM_TotalEvent");
    if (gEvtId_KM_Total == NULL)
    {
        LE_INFO("broadcastKM_TotalEvent: gEvtId_KM_Total is NULL");
        return;
    }
    if(payload.size() == 0)
    {
        LE_INFO("broadcastKM_TotalEvent: payload size is 0");
        return;
    }
	le_event_Report(gEvtId_KM_Total, payload.data(), payload.size());
}

void LegatoServer::broadcastETAT_MAEvent(std::vector<uint8_t> payload)
{
	LE_INFO("broadcastETAT_MAEvent");
    if (gEvtId_ETAT_MA == NULL)
    {
        LE_INFO("broadcastETAT_MAEvent: gEvtId_ETAT_MA is NULL");
        return;
    }
    if(payload.size() == 0)
    {
        LE_INFO("broadcastETAT_MAEvent: payload size is 0");
        return;
    }
	le_event_Report(gEvtId_ETAT_MA, payload.data(), payload.size());
}

void LegatoServer::broadcastVDS_1Event(std::vector<uint8_t> payload)
{
	LE_INFO("broadcastVDS_1Event");
    if (gEvtId_VDS_1 == NULL)
    {
        LE_INFO("broadcastVDS_1Event: gEvtId_VDS_1 is NULL");
        return;
    }
    if(payload.size() == 0)
    {
        LE_INFO("broadcastVDS_1Event: payload size is 0");
        return;
    }
	le_event_Report(gEvtId_VDS_1, payload.data(), payload.size());
}

void LegatoServer::broadcastVDS_2Event(std::vector<uint8_t> payload)
{
	LE_INFO("broadcastVDS_2Event");
    if (gEvtId_VDS_2 == NULL)
    {
        LE_INFO("broadcastVDS_2Event: gEvtId_VDS_2 is NULL");
        return;
    }
    if(payload.size() == 0)
    {
        LE_INFO("broadcastVDS_2Event: payload size is 0");
        return;
    }
	le_event_Report(gEvtId_VDS_2, payload.data(), payload.size());
}
void LegatoServer::broadcastVDS_3Event(std::vector<uint8_t> payload)
{
	LE_INFO("broadcastVDS_3Event");
    if (gEvtId_VDS_3 == NULL)
    {
        LE_INFO("broadcastVDS_3Event: gEvtId_VDS_3 is NULL");
        return;
    }
    if(payload.size() == 0)
    {
        LE_INFO("broadcastVDS_3Event: payload size is 0");
        return;
    }
	le_event_Report(gEvtId_VDS_3, payload.data(), payload.size());
}

void LegatoServer::broadcastVDS_4Event(std::vector<uint8_t> payload)
{
	LE_INFO("broadcastVDS_4Event");
    if (gEvtId_VDS_4 == NULL)
    {
        LE_INFO("broadcastVDS_4Event: gEvtId_VDS_4 is NULL");
        return;
    }
    if(payload.size() == 0)
    {
        LE_INFO("broadcastVDS_4Event: payload size is 0");
        return;
    }
	le_event_Report(gEvtId_VDS_4, payload.data(), payload.size());
}

void LegatoServer::broadcastVDS_5Event(std::vector<uint8_t> payload)
{
	LE_INFO("broadcastVDS_5Event");
    if (gEvtId_VDS_5 == NULL)
    {
        LE_INFO("broadcastVDS_5Event: gEvtId_VDS_5 is NULL");
        return;
    }
    if(payload.size() == 0)
    {
        LE_INFO("broadcastVDS_5Event: payload size is 0");
        return;
    }
	le_event_Report(gEvtId_VDS_5, payload.data(), payload.size());
}

void LegatoServer::broadcastVDS_6Event(std::vector<uint8_t> payload)
{
	LE_INFO("broadcastVDS_6Event");
    if (gEvtId_VDS_6 == NULL)
    {
        LE_INFO("broadcastVDS_6Event: gEvtId_VDS_6 is NULL");
        return;
    }
    if(payload.size() == 0)
    {
        LE_INFO("broadcastVDS_6Event: payload size is 0");
        return;
    }
	le_event_Report(gEvtId_VDS_6, payload.data(), payload.size());
}

void LegatoServer::broadcastBouc_Ceint_AR2DEvent(std::vector<uint8_t> payload)
{
	LE_INFO("broadcastBouc_Ceint_AR2DEvent");
    if (gEvtId_Bouc_Ceint_AR2D == NULL)
    {
        LE_INFO("broadcastBouc_Ceint_AR2DEvent: gEvtId_Bouc_Ceint_AR2D is NULL");
        return;
    }
    if(payload.size() == 0)
    {
        LE_INFO("broadcastBouc_Ceint_AR2DEvent: payload size is 0");
        return;
    }
	le_event_Report(gEvtId_Bouc_Ceint_AR2D, payload.data(), payload.size());
}

void LegatoServer::broadcastBouc_Ceint_AR2GEvent(std::vector<uint8_t> payload)
{
	LE_INFO("broadcastBouc_Ceint_AR2GEvent");
    if (gEvtId_Bouc_Ceint_AR2G == NULL)
    {
        LE_INFO("broadcastBouc_Ceint_AR2GEvent: gEvtId_Bouc_Ceint_AR2G is NULL");
        return;
    }
    if(payload.size() == 0)
    {
        LE_INFO("broadcastBouc_Ceint_AR2GEvent: payload size is 0");
        return;
    }
	le_event_Report(gEvtId_Bouc_Ceint_AR2G, payload.data(), payload.size());
}

void LegatoServer::broadcastBouc_Ceint_AR2MILEvent(std::vector<uint8_t> payload)
{
	LE_INFO("broadcastBouc_Ceint_AR2MILEvent");
    if (gEvtId_Bouc_Ceint_AR2MIL == NULL)
    {
        LE_INFO("broadcastBouc_Ceint_AR2MILEvent: gEvtId_Bouc_Ceint_AR2MIL is NULL");
        return;
    }
    if(payload.size() == 0)
    {
        LE_INFO("broadcastBouc_Ceint_AR2MILEvent: payload size is 0");
        return;
    }
	le_event_Report(gEvtId_Bouc_Ceint_AR2MIL, payload.data(), payload.size());
}

void LegatoServer::broadcastBouc_Ceint_CONDEvent(std::vector<uint8_t> payload)
{
	LE_INFO("broadcastBouc_Ceint_CONDEvent");
    if (gEvtId_Bouc_Ceint_COND == NULL)
    {
        LE_INFO("broadcastBouc_Ceint_CONDEvent: gEvtId_Bouc_Ceint_COND is NULL");
        return;
    }
    if(payload.size() == 0)
    {
        LE_INFO("broadcastBouc_Ceint_CONDEvent: payload size is 0");
        return;
    }
	le_event_Report(gEvtId_Bouc_Ceint_COND, payload.data(), payload.size());
}

void LegatoServer::broadcastBouc_Ceint_PASSEvent(std::vector<uint8_t> payload)
{
	LE_INFO("broadcastBouc_Ceint_PASSEvent");
    if (gEvtId_Bouc_Ceint_PASS == NULL)
    {
        LE_INFO("broadcastBouc_Ceint_PASSEvent: gEvtId_Bouc_Ceint_PASS is NULL");
        return;
    }
    if(payload.size() == 0)
    {
        LE_INFO("broadcastBouc_Ceint_PASSEvent: payload size is 0");
        return;
    }
	le_event_Report(gEvtId_Bouc_Ceint_PASS, payload.data(), payload.size());
}

void LegatoServer::broadcastBouc_Ceint_AR3DEvent(std::vector<uint8_t> payload)
{
	LE_INFO("broadcastBouc_Ceint_AR3DEvent");
    if (gEvtId_Bouc_Ceint_AR3D == NULL)
    {
        LE_INFO("broadcastBouc_Ceint_AR3DEvent: gEvtId_Bouc_Ceint_AR3D is NULL");
        return;
    }
    if(payload.size() == 0)
    {
        LE_INFO("broadcastBouc_Ceint_AR3DEvent: payload size is 0");
        return;
    }
	le_event_Report(gEvtId_Bouc_Ceint_AR3D, payload.data(), payload.size());
}

void LegatoServer::broadcastBouc_Ceint_AR3GEvent(std::vector<uint8_t> payload)
{
	LE_INFO("broadcastBouc_Ceint_AR3GEvent");
    if (gEvtId_Bouc_Ceint_AR3G == NULL)
    {
        LE_INFO("broadcastBouc_Ceint_AR3GEvent: gEvtId_Bouc_Ceint_AR3G is NULL");
        return;
    }
    if(payload.size() == 0)
    {
        LE_INFO("broadcastBouc_Ceint_AR3GEvent: payload size is 0");
        return;
    }
	le_event_Report(gEvtId_Bouc_Ceint_AR3G, payload.data(), payload.size());
}

void LegatoServer::broadcastBouc_Ceint_AVMILEvent(std::vector<uint8_t> payload)
{
	LE_INFO("broadcastBouc_Ceint_AVMILEvent");
    if (gEvtId_Bouc_Ceint_AVMIL == NULL)
    {
        LE_INFO("broadcastBouc_Ceint_AVMILEvent: gEvtId_Bouc_Ceint_AVMIL is NULL");
        return;
    }
    if(payload.size() == 0)
    {
        LE_INFO("broadcastBouc_Ceint_AVMILEvent: payload size is 0");
        return;
    }
	le_event_Report(gEvtId_Bouc_Ceint_AVMIL, payload.data(), payload.size());
}

void LegatoServer::broadcast_442hKEY_POS_Event(std::vector<uint8_t> payload)
{
	LE_INFO("broadcast_442hKEY_POS_Event");
    if (gEvtId_442hKEY_POS == NULL)
    {
        LE_INFO("broadcast_442hKEY_POS_Event: gEvtId_442hKEY_POS is NULL");
        return;
    }
    if(payload.size() == 0)
    {
        LE_INFO("broadcast_442hKEY_POS_Event: payload size is 0");
        return;
    }
	le_event_Report(gEvtId_442hKEY_POS, payload.data(), payload.size());
}

void LegatoServer::AdvertiseEvents()
{
	// Create an event Id
    if (gEvtId_Princip_Sev == NULL)
    {
        LE_INFO("AdvertiseEvents: Create gEvtId_Princip_Sev");
        gEvtId_Princip_Sev = le_event_CreateId(EVT_ID_PRINCIP_SEV, sizeof(network_NTW_Signal_HandlerFunc_t));
    }
    
    if (gEvtId_Ecall_Crash == NULL)
    {
        LE_INFO("AdvertiseEvents: Create gEvtId_Ecall_Crash");
        gEvtId_Ecall_Crash = le_event_CreateId(EVT_ID_ECALL_CRASH, sizeof(network_NTW_Signal_HandlerFunc_t));
    }
    if (gEvtId_Crash_Max_Delta_VX == NULL)
    {
        LE_INFO("AdvertiseEvents: Create gEvtId_Crash_Max_Delta_VX");
        gEvtId_Crash_Max_Delta_VX = le_event_CreateId(EVT_ID_CRASH_MAX_DELTA_VX, sizeof(network_NTW_Signal_HandlerFunc_t));
    }
    if (gEvtId_Crash_Max_Delta_VY == NULL)
    {
        LE_INFO("AdvertiseEvents: Create gEvtId_Crash_Max_Delta_VY");
        gEvtId_Crash_Max_Delta_VY = le_event_CreateId(EVT_ID_CRASH_MAX_DELTA_VY, sizeof(network_NTW_Signal_HandlerFunc_t));
    }
    if (gEvtId_Crash_Max_Delta_V_RANGE == NULL)
    {
        LE_INFO("AdvertiseEvents: Create gEvtId_Crash_Max_Delta_V_RANGE");
        gEvtId_Crash_Max_Delta_V_RANGE = le_event_CreateId(EVT_ID_CRASH_MAX_DELTA_V_RANGE, sizeof(network_NTW_Signal_HandlerFunc_t));
    }
    if (gEvtId_Fault_Puls_Cnt_FL == NULL)
    {
        LE_INFO("AdvertiseEvents: Create gEvtId_Fault_Puls_Cnt_FL");
        gEvtId_Fault_Puls_Cnt_FL = le_event_CreateId(EVT_ID_FAULT_PULS_CNT_FL, sizeof(network_NTW_Signal_HandlerFunc_t));
    }
    if (gEvtId_Fault_Puls_Cnt_FR == NULL)
    {
        LE_INFO("AdvertiseEvents: Create gEvtId_Fault_Puls_Cnt_FR");
        gEvtId_Fault_Puls_Cnt_FR = le_event_CreateId(EVT_ID_FAULT_PULS_CNT_FR, sizeof(network_NTW_Signal_HandlerFunc_t));
    }
    if (gEvtId_Fault_Puls_Cnt_RL == NULL)
    {
        LE_INFO("AdvertiseEvents: Create gEvtId_Fault_Puls_Cnt_RL");
        gEvtId_Fault_Puls_Cnt_RL = le_event_CreateId(EVT_ID_FAULT_PULS_CNT_RL, sizeof(network_NTW_Signal_HandlerFunc_t));
    }
    if (gEvtId_Fault_Puls_Cnt_RR == NULL)
    {
        LE_INFO("AdvertiseEvents: Create gEvtId_Fault_Puls_Cnt_RR");
        gEvtId_Fault_Puls_Cnt_RR = le_event_CreateId(EVT_ID_FAULT_PULS_CNT_RR, sizeof(network_NTW_Signal_HandlerFunc_t));
    }
    if (gEvtId_Puls_Cnt_Wheel_FL == NULL)
    {
        LE_INFO("AdvertiseEvents: Create gEvtId_Puls_Cnt_Wheel_FL");
        gEvtId_Puls_Cnt_Wheel_FL = le_event_CreateId(EVT_ID_PULS_CNT_WHEEL_FL, sizeof(network_NTW_Signal_HandlerFunc_t));
    }
    if (gEvtId_Puls_Cnt_Wheel_FR == NULL)
    {
        LE_INFO("AdvertiseEvents: Create gEvtId_Puls_Cnt_Wheel_FR");
        gEvtId_Puls_Cnt_Wheel_FR = le_event_CreateId(EVT_ID_PULS_CNT_WHEEL_FR, sizeof(network_NTW_Signal_HandlerFunc_t));
    }
    if (gEvtId_Puls_Cnt_Wheel_RL == NULL)
    {
        LE_INFO("AdvertiseEvents: Create gEvtId_Puls_Cnt_Wheel_RL");
        gEvtId_Puls_Cnt_Wheel_RL = le_event_CreateId(EVT_ID_PULS_CNT_WHEEL_RL, sizeof(network_NTW_Signal_HandlerFunc_t));
    }
    if (gEvtId_Puls_Cnt_Wheel_RR == NULL)
    {
        LE_INFO("AdvertiseEvents: Create gEvtId_Puls_Cnt_Wheel_RR");
        gEvtId_Puls_Cnt_Wheel_RR = le_event_CreateId(EVT_ID_PULS_CNT_WHEEL_RR, sizeof(network_NTW_Signal_HandlerFunc_t));
    }
    if (gEvtId_KM_Total == NULL)
    {
        LE_INFO("AdvertiseEvents: Create gEvtId_KM_Total");
        gEvtId_KM_Total = le_event_CreateId(EVT_ID_KM_TOTAL, sizeof(network_NTW_Signal_HandlerFunc_t));
    }
    if (gEvtId_ETAT_MA == NULL)
    {
        LE_INFO("AdvertiseEvents: Create gEvtId_ETAT_MA");
        gEvtId_ETAT_MA = le_event_CreateId(EVT_ID_ETAT_MA, sizeof(network_NTW_Signal_HandlerFunc_t));
    }
    if (gEvtId_VDS_1 == NULL)
    {
        LE_INFO("AdvertiseEvents: Create gEvtId_VDS_1");
        gEvtId_VDS_1 = le_event_CreateId(EVT_ID_VDS_1, sizeof(network_NTW_Signal_HandlerFunc_t));
    }
    if (gEvtId_VDS_2 == NULL)
    {
        LE_INFO("AdvertiseEvents: Create gEvtId_VDS_2");
        gEvtId_VDS_2 = le_event_CreateId(EVT_ID_VDS_2, sizeof(network_NTW_Signal_HandlerFunc_t));
    }
    if (gEvtId_VDS_3 == NULL)
    {
        LE_INFO("AdvertiseEvents: Create gEvtId_VDS_3");
        gEvtId_VDS_3 = le_event_CreateId(EVT_ID_VDS_3, sizeof(network_NTW_Signal_HandlerFunc_t));
    }
    if (gEvtId_VDS_4 == NULL)
    {
        LE_INFO("AdvertiseEvents: Create gEvtId_VDS_4");
        gEvtId_VDS_4 = le_event_CreateId(EVT_ID_VDS_4, sizeof(network_NTW_Signal_HandlerFunc_t));
    }
    if (gEvtId_VDS_5 == NULL)
    {
        LE_INFO("AdvertiseEvents: Create gEvtId_VDS_5");
        gEvtId_VDS_5 = le_event_CreateId(EVT_ID_VDS_5, sizeof(network_NTW_Signal_HandlerFunc_t));
    }
    if (gEvtId_VDS_6 == NULL)
    {
        LE_INFO("AdvertiseEvents: Create gEvtId_VDS_6");
        gEvtId_VDS_6 = le_event_CreateId(EVT_ID_VDS_6, sizeof(network_NTW_Signal_HandlerFunc_t));
    }
    if (gEvtId_Bouc_Ceint_AR2D == NULL)
    {
        LE_INFO("AdvertiseEvents: Create gEvtId_Bouc_Ceint_AR2D");
        gEvtId_Bouc_Ceint_AR2D = le_event_CreateId(EVT_ID_BOUC_CEINT_AR2D, sizeof(network_NTW_Signal_HandlerFunc_t));
    }
    if (gEvtId_Bouc_Ceint_AR2G == NULL)
    {
        LE_INFO("AdvertiseEvents: Create gEvtId_Bouc_Ceint_AR2G");
        gEvtId_Bouc_Ceint_AR2G = le_event_CreateId(EVT_ID_BOUC_CEINT_AR2G, sizeof(network_NTW_Signal_HandlerFunc_t));
    }
    if (gEvtId_Bouc_Ceint_AR2MIL == NULL)
    {
        LE_INFO("AdvertiseEvents: Create gEvtId_Bouc_Ceint_AR2MIL");
        gEvtId_Bouc_Ceint_AR2MIL = le_event_CreateId(EVT_ID_BOUC_CEINT_AR2MIL, sizeof(network_NTW_Signal_HandlerFunc_t));
    }
    if (gEvtId_Bouc_Ceint_COND == NULL)
    {
        LE_INFO("AdvertiseEvents: Create gEvtId_Bouc_Ceint_COND");
        gEvtId_Bouc_Ceint_COND = le_event_CreateId(EVT_ID_BOUC_CEINT_COND, sizeof(network_NTW_Signal_HandlerFunc_t));
    }
    if (gEvtId_Bouc_Ceint_PASS == NULL)
    {
        LE_INFO("AdvertiseEvents: Create gEvtId_Bouc_Ceint_PASS");
        gEvtId_Bouc_Ceint_PASS = le_event_CreateId(EVT_ID_BOUC_CEINT_PASS, sizeof(network_NTW_Signal_HandlerFunc_t));
    }
    if (gEvtId_Bouc_Ceint_AR3D == NULL)
    {
        LE_INFO("AdvertiseEvents: Create gEvtId_Bouc_Ceint_AR3D");
        gEvtId_Bouc_Ceint_AR3D = le_event_CreateId(EVT_ID_BOUC_CEINT_AR3D, sizeof(network_NTW_Signal_HandlerFunc_t));
    }
    if (gEvtId_Bouc_Ceint_AR3G == NULL)
    {
        LE_INFO("AdvertiseEvents: Create gEvtId_Bouc_Ceint_AR3G");
        gEvtId_Bouc_Ceint_AR3G = le_event_CreateId(EVT_ID_BOUC_CEINT_AR3G, sizeof(network_NTW_Signal_HandlerFunc_t));
    }
    if (gEvtId_Bouc_Ceint_AVMIL == NULL)
    {
        LE_INFO("AdvertiseEvents: Create gEvtId_Bouc_Ceint_AVMIL");
        gEvtId_Bouc_Ceint_AVMIL = le_event_CreateId(EVT_ID_BOUC_CEINT_AVMIL, sizeof(network_NTW_Signal_HandlerFunc_t));
    }
    if (gEvtId_442hKEY_POS == NULL)
    {
        LE_INFO("AdvertiseEvents: Create gEvtId_442hKEY_POS");
        gEvtId_442hKEY_POS = le_event_CreateId(EVT_ID_442hKEY_POS, sizeof(network_NTW_Signal_HandlerFunc_t));
    }
    if (gEvtId_Synchronize_ChangeHandler == NULL)
    {
        LE_INFO("AdvertiseEvents: Create gEvtId_Synchronize_ChangeHandler");
        gEvtId_Synchronize_ChangeHandler = le_event_CreateId(EVT_ID_Synchronize_ChangeHandler, sizeof(network_NTW_Synchronize_Change_HandlerFunc_t));
    }
    if (gEvtId_SynchronizedHandler == NULL)
    {
        LE_INFO("AdvertiseEvents: Create gEvtId_SynchronizedHandler");
        gEvtId_SynchronizedHandler = le_event_CreateId(EVT_ID_SynchronizedHandler, sizeof(network_NTW_Synchronized_HandlerFunc_t));
    }

}

void LegatoServer::network_SLI_NTW_COMM_Send_Signal_List(const uint8_t* pSignalsPtr, size_t pSignalsSize)
{
    LE_INFO("network_SLI_NTW_COMM_Send_Signal_List, signal Size < %d > ",pSignalsSize);
    std::vector<NetworkManager::NetworkTypes::t_s_NTW_Signal> lSignals;
    for (uint16_t lIndex = 0; lIndex < pSignalsSize / sizeof(struct network_t_s_NTW_Signal); ++lIndex)
    {
        struct network_t_s_NTW_Signal *l_LE_Signal = (struct network_t_s_NTW_Signal *)(pSignalsPtr + (lIndex * sizeof(struct network_t_s_NTW_Signal)));
        NetworkManager::NetworkTypes::t_s_NTW_Signal l_Signal;
        uint16_t originalSignalKey = l_LE_Signal->SignalKey;
        C_COMMONAPI_CLIENT_IMP::calib_num mappedSignalKey = m_ctrl->getCommonapiClient().Tx_ConvertCAPItoMCU((NetworkManager::NetworkTypes::NTW_TXSGN_Key::Literal)originalSignalKey); 
        LE_INFO("network_SLI_NTW_COMM_Send_Signal_List, Input Key < %d > ",originalSignalKey);
        LE_INFO("network_SLI_NTW_COMM_Send_Signal_List, mapped Key < %d > ",mappedSignalKey);
        // Set the mapped key to the signal
        l_Signal.setPSignalKey((NetworkManager::NetworkTypes::NTW_TXSGN_Key::Literal)mappedSignalKey);

        // Set the data size
        l_Signal.setDataSize(l_LE_Signal->DataSize);

        // Copy the data
        std::vector<uint8_t> lData;
        std::copy(l_LE_Signal->Data, (l_LE_Signal->Data) + l_LE_Signal->DataSize, std::back_inserter(lData));
        l_Signal.setData(lData);

        // Add to the list of signals
        lSignals.push_back(l_Signal);
    }
    // Send the signals
    m_ctrl->getCommonapiClient().sendcandata(lSignals, true);
}

network_NTW_NOTIFICATION_HS3_DONNEES_BSI_LENTESETAT_PRINCIP_SEVHandlerRef_t LegatoServer::network_AddNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTESETAT_PRINCIP_SEVHandler(
        network_NTW_Signal_HandlerFunc_t HandlerPtr,
        void* contextPtr
    )
{
	le_event_HandlerRef_t lEvtHdl = NULL;
    LE_ASSERT((HandlerPtr) != NULL);
    // Create an event Id
    if (gEvtId_Princip_Sev == NULL)
    {
        LE_INFO("network_AddNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTESETAT_PRINCIP_SEVHandler : le_event_CreateId");
        gEvtId_Princip_Sev = le_event_CreateId(EVT_ID_PRINCIP_SEV, sizeof(network_NTW_Signal_HandlerFunc_t));
    }
    lEvtHdl = le_event_AddLayeredHandler(EVT_ID_PRINCIP_SEV, gEvtId_Princip_Sev, onPrincip_SEV_SLI,
            (void *) HandlerPtr);
    if (contextPtr != NULL)
        le_event_SetContextPtr(lEvtHdl, contextPtr);

    return ((network_NTW_NOTIFICATION_HS3_DONNEES_BSI_LENTESETAT_PRINCIP_SEVHandlerRef_t) lEvtHdl);
}

void LegatoServer::onPrincip_SEV_SLI(void* pData, void* pfOnEvt) {
   network_NTW_Signal_HandlerFunc_t lHandfunc = (network_NTW_Signal_HandlerFunc_t) pfOnEvt;
   LE_ASSERT(pData!= NULL);   

   if (lHandfunc == NULL) {
	    LE_INFO("onPrincip_SEV_SLI : lHandfunc == NULL");
        return;
   }
   lHandfunc(NETWORK_NTW_RX_MSG_HS3_DONNEES_BSI_LENTES_SIG_ETAT_PRINCIP_SEV, (const uint8_t*) pData, sizeof(network_NTW_Signal_HandlerFunc_t), le_event_GetContextPtr());
}

void LegatoServer::network_RemoveNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTESETAT_PRINCIP_SEVHandler(network_NTW_NOTIFICATION_HS3_DONNEES_BSI_LENTESETAT_PRINCIP_SEVHandlerRef_t handlerRef)
{
	 le_event_RemoveHandler((le_event_HandlerRef_t) handlerRef);
}

network_NTW_NOTIFICATION_HS3_ETAT_INFO_CRASHECALL_CRASHHandlerRef_t LegatoServer::network_AddNTW_NOTIFICATION_HS3_ETAT_INFO_CRASHECALL_CRASHHandler(
    network_NTW_Signal_HandlerFunc_t HandlerPtr,
    void* contextPtr
)
{
le_event_HandlerRef_t lEvtHdl = NULL;
LE_ASSERT((HandlerPtr) != NULL);
// Create an event Id
if (gEvtId_Ecall_Crash == NULL)
{
    LE_INFO("network_AddNTW_NOTIFICATION_HS3_ETAT_INFO_CRASHECALL_CRASHHandler : le_event_CreateId");
    gEvtId_Ecall_Crash = le_event_CreateId(EVT_ID_ECALL_CRASH, sizeof(network_NTW_Signal_HandlerFunc_t));
}
lEvtHdl = le_event_AddLayeredHandler(EVT_ID_ECALL_CRASH, gEvtId_Ecall_Crash, onCrashECALL_CRASH,
        (void *) HandlerPtr);
if (contextPtr != NULL)
    le_event_SetContextPtr(lEvtHdl, contextPtr);

return ((network_NTW_NOTIFICATION_HS3_ETAT_INFO_CRASHECALL_CRASHHandlerRef_t) lEvtHdl);
}

void LegatoServer::onCrashECALL_CRASH(void* pData, void* pfOnEvt) {
network_NTW_Signal_HandlerFunc_t lHandfunc = (network_NTW_Signal_HandlerFunc_t) pfOnEvt;
LE_ASSERT(pData!= NULL);   

if (lHandfunc == NULL) {
    LE_INFO("onCrashECALL_CRASH : lHandfunc == NULL");
    return;
}
lHandfunc(NETWORK_NTW_RX_MSG_HS3_ETAT_INFO_CRASH_SIG_ECALL_CRASH, (const uint8_t*) pData, sizeof(network_NTW_Signal_HandlerFunc_t), le_event_GetContextPtr());
}

void LegatoServer::network_RemoveNTW_NOTIFICATION_HS3_ETAT_INFO_CRASHECALL_CRASHHandler(network_NTW_NOTIFICATION_HS3_ETAT_INFO_CRASHECALL_CRASHHandlerRef_t handlerRef)
{
 le_event_RemoveHandler((le_event_HandlerRef_t) handlerRef);
}

network_NTW_NOTIFICATION_ETAT_INFO_CRASH_19CRASH_MAX_DELTA_VXHandlerRef_t LegatoServer::network_AddNTW_NOTIFICATION_ETAT_INFO_CRASH_19CRASH_MAX_DELTA_VXHandler(
    network_NTW_Signal_HandlerFunc_t HandlerPtr,
    void* contextPtr
)
{
le_event_HandlerRef_t lEvtHdl = NULL;
LE_ASSERT((HandlerPtr) != NULL);
// Create an event Id
if (gEvtId_Crash_Max_Delta_VX == NULL)
{
    LE_INFO("network_AddNTW_NOTIFICATION_ETAT_INFO_CRASH_19CRASH_MAX_DELTA_VXHandler : le_event_CreateId");
    gEvtId_Crash_Max_Delta_VX = le_event_CreateId(EVT_ID_CRASH_MAX_DELTA_VX, sizeof(network_NTW_Signal_HandlerFunc_t));
}
lEvtHdl = le_event_AddLayeredHandler(EVT_ID_CRASH_MAX_DELTA_VX, gEvtId_Crash_Max_Delta_VX, onCrash_Max_Delta_VX,
        (void *) HandlerPtr);
if (contextPtr != NULL)
    le_event_SetContextPtr(lEvtHdl, contextPtr);

return ((network_NTW_NOTIFICATION_ETAT_INFO_CRASH_19CRASH_MAX_DELTA_VXHandlerRef_t) lEvtHdl);
}

void LegatoServer::onCrash_Max_Delta_VX(void* pData, void* pfOnEvt) {
network_NTW_Signal_HandlerFunc_t lHandfunc = (network_NTW_Signal_HandlerFunc_t) pfOnEvt;
LE_ASSERT(pData!= NULL);   

if (lHandfunc == NULL) {
    LE_INFO("onCrash_Max_Delta_VX : lHandfunc == NULL");
    return;
}
lHandfunc(NETWORK_NTW_RX_MSG_ETAT_INFO_CRASH_19_SIG_CRASH_MAX_DELTA_VX, (const uint8_t*) pData, sizeof(network_NTW_Signal_HandlerFunc_t), le_event_GetContextPtr());
}

void LegatoServer::network_RemoveNTW_NOTIFICATION_ETAT_INFO_CRASH_19CRASH_MAX_DELTA_VXHandler(network_NTW_NOTIFICATION_ETAT_INFO_CRASH_19CRASH_MAX_DELTA_VXHandlerRef_t handlerRef)
{
 le_event_RemoveHandler((le_event_HandlerRef_t) handlerRef);
}

network_NTW_NOTIFICATION_ETAT_INFO_CRASH_19CRASH_MAX_DELTA_V_RANGEHandlerRef_t LegatoServer::network_AddNTW_NOTIFICATION_ETAT_INFO_CRASH_19CRASH_MAX_DELTA_V_RANGEHandler(
    network_NTW_Signal_HandlerFunc_t HandlerPtr,
    void* contextPtr
)
{
le_event_HandlerRef_t lEvtHdl = NULL;
LE_ASSERT((HandlerPtr) != NULL);
// Create an event Id
if (gEvtId_Crash_Max_Delta_V_RANGE == NULL)
{
    LE_INFO("network_AddNTW_NOTIFICATION_ETAT_INFO_CRASH_19CRASH_MAX_DELTA_V_RangeHandler : le_event_CreateId");
    gEvtId_Crash_Max_Delta_V_RANGE = le_event_CreateId(EVT_ID_CRASH_MAX_DELTA_V_RANGE, sizeof(network_NTW_Signal_HandlerFunc_t));
}
lEvtHdl = le_event_AddLayeredHandler(EVT_ID_CRASH_MAX_DELTA_V_RANGE, gEvtId_Crash_Max_Delta_V_RANGE, onCrash_Max_Delta_V_Range,
        (void *) HandlerPtr);
if (contextPtr != NULL)
    le_event_SetContextPtr(lEvtHdl, contextPtr);

return ((network_NTW_NOTIFICATION_ETAT_INFO_CRASH_19CRASH_MAX_DELTA_V_RANGEHandlerRef_t) lEvtHdl);
}

void LegatoServer::onCrash_Max_Delta_V_Range(void* pData, void* pfOnEvt) {
network_NTW_Signal_HandlerFunc_t lHandfunc = (network_NTW_Signal_HandlerFunc_t) pfOnEvt;
LE_ASSERT(pData!= NULL);   

if (lHandfunc == NULL) {
    LE_INFO("onCrash_Max_Delta_V_Range : lHandfunc == NULL");
    return;
}
lHandfunc(NETWORK_NTW_RX_MSG_ETAT_INFO_CRASH_19_SIG_CRASH_MAX_DELTA_V_RANGE, (const uint8_t*) pData, sizeof(network_NTW_Signal_HandlerFunc_t), le_event_GetContextPtr());
}

void LegatoServer::network_RemoveNTW_NOTIFICATION_ETAT_INFO_CRASH_19CRASH_MAX_DELTA_V_RANGEHandler(network_NTW_NOTIFICATION_ETAT_INFO_CRASH_19CRASH_MAX_DELTA_V_RANGEHandlerRef_t handlerRef)
{
 le_event_RemoveHandler((le_event_HandlerRef_t) handlerRef);
}

network_NTW_NOTIFICATION_ETAT_INFO_CRASH_19CRASH_MAX_DELTA_VYHandlerRef_t LegatoServer::network_AddNTW_NOTIFICATION_ETAT_INFO_CRASH_19CRASH_MAX_DELTA_VYHandler(
    network_NTW_Signal_HandlerFunc_t HandlerPtr,
    void* contextPtr
)
{
le_event_HandlerRef_t lEvtHdl = NULL;
LE_ASSERT((HandlerPtr) != NULL);
// Create an event Id
if (gEvtId_Crash_Max_Delta_VY == NULL)
{
    LE_INFO("network_AddNTW_NOTIFICATION_ETAT_INFO_CRASH_19CRASH_MAX_DELTA_VYHandler : le_event_CreateId");
    gEvtId_Crash_Max_Delta_VY = le_event_CreateId(EVT_ID_CRASH_MAX_DELTA_VY, sizeof(network_NTW_Signal_HandlerFunc_t));
}
lEvtHdl = le_event_AddLayeredHandler(EVT_ID_CRASH_MAX_DELTA_VY, gEvtId_Crash_Max_Delta_VY, onCrash_Max_Delta_VY,
        (void *) HandlerPtr);
if (contextPtr != NULL)
    le_event_SetContextPtr(lEvtHdl, contextPtr);

return ((network_NTW_NOTIFICATION_ETAT_INFO_CRASH_19CRASH_MAX_DELTA_VYHandlerRef_t) lEvtHdl);
}

void LegatoServer::onCrash_Max_Delta_VY(void* pData, void* pfOnEvt) {
network_NTW_Signal_HandlerFunc_t lHandfunc = (network_NTW_Signal_HandlerFunc_t) pfOnEvt;
LE_ASSERT(pData!= NULL);   

if (lHandfunc == NULL) {
    LE_INFO("onCrash_Max_Delta_VY : lHandfunc == NULL");
    return;
}
lHandfunc(NETWORK_NTW_RX_MSG_ETAT_INFO_CRASH_19_SIG_CRASH_MAX_DELTA_VY, (const uint8_t*) pData, sizeof(network_NTW_Signal_HandlerFunc_t), le_event_GetContextPtr());
}

void LegatoServer::network_RemoveNTW_NOTIFICATION_ETAT_INFO_CRASH_19CRASH_MAX_DELTA_VYHandler(network_NTW_NOTIFICATION_ETAT_INFO_CRASH_19CRASH_MAX_DELTA_VYHandlerRef_t handlerRef)
{
 le_event_RemoveHandler((le_event_HandlerRef_t) handlerRef);
}

network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_FLHandlerRef_t LegatoServer::network_AddNTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_FLHandler(
    network_NTW_Signal_HandlerFunc_t HandlerPtr,
    void* contextPtr
)
{
le_event_HandlerRef_t lEvtHdl = NULL;
LE_ASSERT((HandlerPtr) != NULL);
// Create an event Id
if (gEvtId_Fault_Puls_Cnt_FL == NULL)
{
    LE_INFO("network_AddNTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_FLHandler : le_event_CreateId");
    gEvtId_Fault_Puls_Cnt_FL = le_event_CreateId(EVT_ID_FAULT_PULS_CNT_FL, sizeof(network_NTW_Signal_HandlerFunc_t));
}
lEvtHdl = le_event_AddLayeredHandler(EVT_ID_FAULT_PULS_CNT_FL, gEvtId_Fault_Puls_Cnt_FL, onFault_Puls_Cnt_FL,
        (void *) HandlerPtr);
if (contextPtr != NULL)
    le_event_SetContextPtr(lEvtHdl, contextPtr);

return ((network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_FLHandlerRef_t) lEvtHdl);
}

void LegatoServer::onFault_Puls_Cnt_FL(void* pData, void* pfOnEvt) {
network_NTW_Signal_HandlerFunc_t lHandfunc = (network_NTW_Signal_HandlerFunc_t) pfOnEvt;
LE_ASSERT(pData!= NULL);   

if (lHandfunc == NULL) {
    LE_INFO("onFault_Puls_Cnt_FL : lHandfunc == NULL");
    return;
}
lHandfunc(NETWORK_NTW_RX_MSG_HS3_HS1_DYN_UCF_SIG_FAULT_PULS_CNT_FL, (const uint8_t*) pData, sizeof(network_NTW_Signal_HandlerFunc_t), le_event_GetContextPtr());
}

void LegatoServer::network_RemoveNTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_FLHandler(network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_FLHandlerRef_t handlerRef)
{
 le_event_RemoveHandler((le_event_HandlerRef_t) handlerRef);
}

network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_FRHandlerRef_t LegatoServer::network_AddNTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_FRHandler(
    network_NTW_Signal_HandlerFunc_t HandlerPtr,
    void* contextPtr
)
{
le_event_HandlerRef_t lEvtHdl = NULL;
LE_ASSERT((HandlerPtr) != NULL);
// Create an event Id
if (gEvtId_Fault_Puls_Cnt_FR == NULL)
{
    LE_INFO("network_AddNTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_FRHandler : le_event_CreateId");
    gEvtId_Fault_Puls_Cnt_FR = le_event_CreateId(EVT_ID_FAULT_PULS_CNT_FR, sizeof(network_NTW_Signal_HandlerFunc_t));
}
lEvtHdl = le_event_AddLayeredHandler(EVT_ID_FAULT_PULS_CNT_FR, gEvtId_Fault_Puls_Cnt_FR, onFault_Puls_Cnt_FR,
        (void *) HandlerPtr);
if (contextPtr != NULL)
    le_event_SetContextPtr(lEvtHdl, contextPtr);

return ((network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_FRHandlerRef_t) lEvtHdl);
}

void LegatoServer::onFault_Puls_Cnt_FR(void* pData, void* pfOnEvt) {
network_NTW_Signal_HandlerFunc_t lHandfunc = (network_NTW_Signal_HandlerFunc_t) pfOnEvt;
LE_ASSERT(pData!= NULL);   

if (lHandfunc == NULL) {
    LE_INFO("onFault_Puls_Cnt_FR : lHandfunc == NULL");
    return;
}
lHandfunc(NETWORK_NTW_RX_MSG_HS3_HS1_DYN_UCF_SIG_FAULT_PULS_CNT_FR, (const uint8_t*) pData, sizeof(network_NTW_Signal_HandlerFunc_t), le_event_GetContextPtr());
}

void LegatoServer::network_RemoveNTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_FRHandler(network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_FRHandlerRef_t handlerRef)
{
 le_event_RemoveHandler((le_event_HandlerRef_t) handlerRef);
}

network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_RLHandlerRef_t LegatoServer::network_AddNTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_RLHandler(
    network_NTW_Signal_HandlerFunc_t HandlerPtr,
    void* contextPtr
)
{
le_event_HandlerRef_t lEvtHdl = NULL;
LE_ASSERT((HandlerPtr) != NULL);
// Create an event Id
if (gEvtId_Fault_Puls_Cnt_RL == NULL)
{
    LE_INFO("network_AddNTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_RLHandler : le_event_CreateId");
    gEvtId_Fault_Puls_Cnt_RL = le_event_CreateId(EVT_ID_FAULT_PULS_CNT_RL, sizeof(network_NTW_Signal_HandlerFunc_t));
}
lEvtHdl = le_event_AddLayeredHandler(EVT_ID_FAULT_PULS_CNT_RL, gEvtId_Fault_Puls_Cnt_RL, onFault_Puls_Cnt_RL,
        (void *) HandlerPtr);
if (contextPtr != NULL)
    le_event_SetContextPtr(lEvtHdl, contextPtr);

return ((network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_RLHandlerRef_t) lEvtHdl);
}

void LegatoServer::onFault_Puls_Cnt_RL(void* pData, void* pfOnEvt) {
network_NTW_Signal_HandlerFunc_t lHandfunc = (network_NTW_Signal_HandlerFunc_t) pfOnEvt;
LE_ASSERT(pData!= NULL);   

if (lHandfunc == NULL) {
    LE_INFO("onFault_Puls_Cnt_RL : lHandfunc == NULL");
    return;
}
lHandfunc(NETWORK_NTW_RX_MSG_HS3_HS1_DYN_UCF_SIG_FAULT_PULS_CNT_RL, (const uint8_t*) pData, sizeof(network_NTW_Signal_HandlerFunc_t), le_event_GetContextPtr());
}

void LegatoServer::network_RemoveNTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_RLHandler(network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_RLHandlerRef_t handlerRef)
{
 le_event_RemoveHandler((le_event_HandlerRef_t) handlerRef);
}

network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_RRHandlerRef_t LegatoServer::network_AddNTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_RRHandler(
    network_NTW_Signal_HandlerFunc_t HandlerPtr,
    void* contextPtr
)
{
le_event_HandlerRef_t lEvtHdl = NULL;
LE_ASSERT((HandlerPtr) != NULL);
// Create an event Id
if (gEvtId_Fault_Puls_Cnt_RR == NULL)
{
    LE_INFO("network_AddNTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_RRHandler : le_event_CreateId");
    gEvtId_Fault_Puls_Cnt_RR = le_event_CreateId(EVT_ID_FAULT_PULS_CNT_RR, sizeof(network_NTW_Signal_HandlerFunc_t));
}
lEvtHdl = le_event_AddLayeredHandler(EVT_ID_FAULT_PULS_CNT_RR, gEvtId_Fault_Puls_Cnt_RR, onFault_Puls_Cnt_RR,
        (void *) HandlerPtr);
if (contextPtr != NULL)
    le_event_SetContextPtr(lEvtHdl, contextPtr);

return ((network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_RRHandlerRef_t) lEvtHdl);
}

void LegatoServer::onFault_Puls_Cnt_RR(void* pData, void* pfOnEvt) {
network_NTW_Signal_HandlerFunc_t lHandfunc = (network_NTW_Signal_HandlerFunc_t) pfOnEvt;
LE_ASSERT(pData!= NULL);   

if (lHandfunc == NULL) {
    LE_INFO("onFault_Puls_Cnt_RR : lHandfunc == NULL");
    return;
}
lHandfunc(NETWORK_NTW_RX_MSG_HS3_HS1_DYN_UCF_SIG_FAULT_PULS_CNT_RR, (const uint8_t*) pData, sizeof(network_NTW_Signal_HandlerFunc_t), le_event_GetContextPtr());
}

void LegatoServer::network_RemoveNTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_RRHandler(network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_RRHandlerRef_t handlerRef)
{
 le_event_RemoveHandler((le_event_HandlerRef_t) handlerRef);
}

network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_FLHandlerRef_t LegatoServer::network_AddNTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_FLHandler(
    network_NTW_Signal_HandlerFunc_t HandlerPtr,
    void* contextPtr
)
{
le_event_HandlerRef_t lEvtHdl = NULL;
LE_ASSERT((HandlerPtr) != NULL);
// Create an event Id
if (gEvtId_Puls_Cnt_Wheel_FL == NULL)
{
    LE_INFO("network_AddNTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_FLHandler : le_event_CreateId");
    gEvtId_Puls_Cnt_Wheel_FL = le_event_CreateId(EVT_ID_PULS_CNT_WHEEL_FL, sizeof(network_NTW_Signal_HandlerFunc_t));
}
lEvtHdl = le_event_AddLayeredHandler(EVT_ID_PULS_CNT_WHEEL_FL, gEvtId_Puls_Cnt_Wheel_FL, onPuls_Cnt_Wheel_FL,
        (void *) HandlerPtr);
if (contextPtr != NULL)
    le_event_SetContextPtr(lEvtHdl, contextPtr);

return ((network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_FLHandlerRef_t) lEvtHdl);
}

void LegatoServer::onPuls_Cnt_Wheel_FL(void* pData, void* pfOnEvt) {
network_NTW_Signal_HandlerFunc_t lHandfunc = (network_NTW_Signal_HandlerFunc_t) pfOnEvt;
LE_ASSERT(pData!= NULL);   

if (lHandfunc == NULL) {
    LE_INFO("onPuls_Cnt_Wheel_FL : lHandfunc == NULL");
    return;
}
lHandfunc(NETWORK_NTW_RX_MSG_HS3_HS1_DYN_UCF_SIG_PULS_CNT_WHEEL_FL, (const uint8_t*) pData, sizeof(network_NTW_Signal_HandlerFunc_t), le_event_GetContextPtr());
}

void LegatoServer::network_RemoveNTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_FLHandler(network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_FLHandlerRef_t handlerRef)
{
 le_event_RemoveHandler((le_event_HandlerRef_t) handlerRef);
}

network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_FRHandlerRef_t LegatoServer::network_AddNTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_FRHandler(
    network_NTW_Signal_HandlerFunc_t HandlerPtr,
    void* contextPtr
)
{
le_event_HandlerRef_t lEvtHdl = NULL;
LE_ASSERT((HandlerPtr) != NULL);
// Create an event Id
if (gEvtId_Puls_Cnt_Wheel_FR == NULL)
{
    LE_INFO("network_AddNTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_FRHandler : le_event_CreateId");
    gEvtId_Puls_Cnt_Wheel_FR = le_event_CreateId(EVT_ID_PULS_CNT_WHEEL_FR, sizeof(network_NTW_Signal_HandlerFunc_t));
}
lEvtHdl = le_event_AddLayeredHandler(EVT_ID_PULS_CNT_WHEEL_FR, gEvtId_Puls_Cnt_Wheel_FR, onPuls_Cnt_Wheel_FR,
        (void *) HandlerPtr);
if (contextPtr != NULL)
    le_event_SetContextPtr(lEvtHdl, contextPtr);

return ((network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_FRHandlerRef_t) lEvtHdl);
}

void LegatoServer::onPuls_Cnt_Wheel_FR(void* pData, void* pfOnEvt) {
network_NTW_Signal_HandlerFunc_t lHandfunc = (network_NTW_Signal_HandlerFunc_t) pfOnEvt;
LE_ASSERT(pData!= NULL);   

if (lHandfunc == NULL) {
    LE_INFO("onPuls_Cnt_Wheel_FR : lHandfunc == NULL");
    return;
}
lHandfunc(NETWORK_NTW_RX_MSG_HS3_HS1_DYN_UCF_SIG_PULS_CNT_WHEEL_FR, (const uint8_t*) pData, sizeof(network_NTW_Signal_HandlerFunc_t), le_event_GetContextPtr());
}

void LegatoServer::network_RemoveNTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_FRHandler(network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_FRHandlerRef_t handlerRef)
{
 le_event_RemoveHandler((le_event_HandlerRef_t) handlerRef);
}

network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_RLHandlerRef_t LegatoServer::network_AddNTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_RLHandler(
    network_NTW_Signal_HandlerFunc_t HandlerPtr,
    void* contextPtr
)
{
le_event_HandlerRef_t lEvtHdl = NULL;
LE_ASSERT((HandlerPtr) != NULL);
// Create an event Id
if (gEvtId_Puls_Cnt_Wheel_RL == NULL)
{
    LE_INFO("network_AddNTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_RLHandler : le_event_CreateId");
    gEvtId_Puls_Cnt_Wheel_RL = le_event_CreateId(EVT_ID_PULS_CNT_WHEEL_RL, sizeof(network_NTW_Signal_HandlerFunc_t));
}
lEvtHdl = le_event_AddLayeredHandler(EVT_ID_PULS_CNT_WHEEL_RL, gEvtId_Puls_Cnt_Wheel_RL, onPuls_Cnt_Wheel_RL,
        (void *) HandlerPtr);
if (contextPtr != NULL)
    le_event_SetContextPtr(lEvtHdl, contextPtr);

return ((network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_RLHandlerRef_t) lEvtHdl);
}

void LegatoServer::onPuls_Cnt_Wheel_RL(void* pData, void* pfOnEvt) {
network_NTW_Signal_HandlerFunc_t lHandfunc = (network_NTW_Signal_HandlerFunc_t) pfOnEvt;
LE_ASSERT(pData!= NULL);   

if (lHandfunc == NULL) {
    LE_INFO("onPuls_Cnt_Wheel_RL : lHandfunc == NULL");
    return;
}
lHandfunc(NETWORK_NTW_RX_MSG_HS3_HS1_DYN_UCF_SIG_PULS_CNT_WHEEL_RL, (const uint8_t*) pData, sizeof(network_NTW_Signal_HandlerFunc_t), le_event_GetContextPtr());
}

void LegatoServer::network_RemoveNTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_RLHandler(network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_RLHandlerRef_t handlerRef)
{
 le_event_RemoveHandler((le_event_HandlerRef_t) handlerRef);
}

network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_RRHandlerRef_t LegatoServer::network_AddNTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_RRHandler(
    network_NTW_Signal_HandlerFunc_t HandlerPtr,
    void* contextPtr
)
{
le_event_HandlerRef_t lEvtHdl = NULL;
LE_ASSERT((HandlerPtr) != NULL);
// Create an event Id
if (gEvtId_Puls_Cnt_Wheel_RR == NULL)
{
    LE_INFO("network_AddNTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_RRHandler : le_event_CreateId");
    gEvtId_Puls_Cnt_Wheel_RR = le_event_CreateId(EVT_ID_PULS_CNT_WHEEL_RR, sizeof(network_NTW_Signal_HandlerFunc_t));
}
lEvtHdl = le_event_AddLayeredHandler(EVT_ID_PULS_CNT_WHEEL_RR, gEvtId_Puls_Cnt_Wheel_RR, onPuls_Cnt_Wheel_RR,
        (void *) HandlerPtr);
if (contextPtr != NULL)
    le_event_SetContextPtr(lEvtHdl, contextPtr);

return ((network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_RRHandlerRef_t) lEvtHdl);
}

void LegatoServer::onPuls_Cnt_Wheel_RR(void* pData, void* pfOnEvt) {
network_NTW_Signal_HandlerFunc_t lHandfunc = (network_NTW_Signal_HandlerFunc_t) pfOnEvt;
LE_ASSERT(pData!= NULL);   

if (lHandfunc == NULL) {
    LE_INFO("onPuls_Cnt_Wheel_RR : lHandfunc == NULL");
    return;
}
lHandfunc(NETWORK_NTW_RX_MSG_HS3_HS1_DYN_UCF_SIG_PULS_CNT_WHEEL_RR, (const uint8_t*) pData, sizeof(network_NTW_Signal_HandlerFunc_t), le_event_GetContextPtr());
}

void LegatoServer::network_RemoveNTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_RRHandler(network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_RRHandlerRef_t handlerRef)
{
 le_event_RemoveHandler((le_event_HandlerRef_t) handlerRef);
}

network_NTW_NOTIFICATION_HS3_DONNEES_BSI_LENTESKM_TOTALHandlerRef_t LegatoServer::network_AddNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTESKM_TOTALHandler(
    network_NTW_Signal_HandlerFunc_t HandlerPtr,
    void* contextPtr
)
{
le_event_HandlerRef_t lEvtHdl = NULL;
LE_ASSERT((HandlerPtr) != NULL);
// Create an event Id
if (gEvtId_KM_Total == NULL)
{
    LE_INFO("network_AddNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTESKM_TOTALHandler : le_event_CreateId");
    gEvtId_KM_Total = le_event_CreateId(EVT_ID_KM_TOTAL, sizeof(network_NTW_Signal_HandlerFunc_t));
}
lEvtHdl = le_event_AddLayeredHandler(EVT_ID_KM_TOTAL, gEvtId_KM_Total, onKM_Total,
        (void *) HandlerPtr);
if (contextPtr != NULL)
    le_event_SetContextPtr(lEvtHdl, contextPtr);

return ((network_NTW_NOTIFICATION_HS3_DONNEES_BSI_LENTESKM_TOTALHandlerRef_t) lEvtHdl);
}

void LegatoServer::onKM_Total(void* pData, void* pfOnEvt) {
network_NTW_Signal_HandlerFunc_t lHandfunc = (network_NTW_Signal_HandlerFunc_t) pfOnEvt;
LE_ASSERT(pData!= NULL);   

if (lHandfunc == NULL) {
    LE_INFO("onKM_Total : lHandfunc == NULL");
    return;
}
lHandfunc(NETWORK_NTW_RX_MSG_HS3_DONNEES_BSI_LENTES_SIG_KM_TOTAL, (const uint8_t*) pData, sizeof(network_NTW_Signal_HandlerFunc_t), le_event_GetContextPtr());
}

void LegatoServer::network_RemoveNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTESKM_TOTALHandler(network_NTW_NOTIFICATION_HS3_DONNEES_BSI_LENTESKM_TOTALHandlerRef_t handlerRef)
{
 le_event_RemoveHandler((le_event_HandlerRef_t) handlerRef);
}

network_NTW_NOTIFICATION_HS3_DONNEES_BSI_LENTESETAT_MAHandlerRef_t LegatoServer::network_AddNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTESETAT_MAHandler(
    network_NTW_Signal_HandlerFunc_t HandlerPtr,
    void* contextPtr
)
{
le_event_HandlerRef_t lEvtHdl = NULL;
LE_ASSERT((HandlerPtr) != NULL);
// Create an event Id
if (gEvtId_ETAT_MA == NULL)
{
    LE_INFO("network_AddNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTESETAT_MAHandler : le_event_CreateId");
    gEvtId_ETAT_MA = le_event_CreateId(EVT_ID_ETAT_MA, sizeof(network_NTW_Signal_HandlerFunc_t));
}
lEvtHdl = le_event_AddLayeredHandler(EVT_ID_ETAT_MA, gEvtId_ETAT_MA, onETAT_MA,
        (void *) HandlerPtr);
if (contextPtr != NULL)
    le_event_SetContextPtr(lEvtHdl, contextPtr);

return ((network_NTW_NOTIFICATION_HS3_DONNEES_BSI_LENTESETAT_MAHandlerRef_t) lEvtHdl);
}

void LegatoServer::onETAT_MA(void* pData, void* pfOnEvt) {
network_NTW_Signal_HandlerFunc_t lHandfunc = (network_NTW_Signal_HandlerFunc_t) pfOnEvt;
LE_ASSERT(pData!= NULL);   

if (lHandfunc == NULL) {
    LE_INFO("onETAT_MA : lHandfunc == NULL");
    return;
}
lHandfunc(NETWORK_NTW_RX_MSG_HS3_DONNEES_BSI_LENTES_SIG_ETAT_MA, (const uint8_t*) pData, sizeof(network_NTW_Signal_HandlerFunc_t), le_event_GetContextPtr());
}

void LegatoServer::network_RemoveNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTESETAT_MAHandler(network_NTW_NOTIFICATION_HS3_DONNEES_BSI_LENTESETAT_MAHandlerRef_t handlerRef)
{
 le_event_RemoveHandler((le_event_HandlerRef_t) handlerRef);
}

network_NTW_NOTIFICATION_HS3_VIN_VDSVDS_1HandlerRef_t LegatoServer::network_AddNTW_NOTIFICATION_HS3_VIN_VDSVDS_1Handler(
    network_NTW_Signal_HandlerFunc_t HandlerPtr,
    void* contextPtr
)
{
le_event_HandlerRef_t lEvtHdl = NULL;
LE_ASSERT((HandlerPtr) != NULL);
// Create an event Id
if (gEvtId_VDS_1== NULL)
{
    LE_INFO("network_AddNTW_NOTIFICATION_HS3_VIN_VDSVDS_1Handler : le_event_CreateId");
    gEvtId_VDS_1 = le_event_CreateId(EVT_ID_VDS_1, sizeof(network_NTW_Signal_HandlerFunc_t));
}
lEvtHdl = le_event_AddLayeredHandler(EVT_ID_VDS_1, gEvtId_VDS_1, onVDS_1,
        (void *) HandlerPtr);
if (contextPtr != NULL)
    le_event_SetContextPtr(lEvtHdl, contextPtr);

return ((network_NTW_NOTIFICATION_HS3_VIN_VDSVDS_1HandlerRef_t) lEvtHdl);
}

void LegatoServer::onVDS_1(void* pData, void* pfOnEvt) {
network_NTW_Signal_HandlerFunc_t lHandfunc = (network_NTW_Signal_HandlerFunc_t) pfOnEvt;
LE_ASSERT(pData!= NULL);   

if (lHandfunc == NULL) {
    LE_INFO("onVDS_1 : lHandfunc == NULL");
    return;
}
lHandfunc(NETWORK_NTW_RX_MSG_HS3_VIN_VDS_SIG_VDS_1, (const uint8_t*) pData, sizeof(network_NTW_Signal_HandlerFunc_t), le_event_GetContextPtr());
}

void LegatoServer::network_RemoveNTW_NOTIFICATION_HS3_VIN_VDSVDS_1Handler(network_NTW_NOTIFICATION_HS3_VIN_VDSVDS_1HandlerRef_t handlerRef)
{
 le_event_RemoveHandler((le_event_HandlerRef_t) handlerRef);
}

network_NTW_NOTIFICATION_HS3_VIN_VDSVDS_2HandlerRef_t LegatoServer::network_AddNTW_NOTIFICATION_HS3_VIN_VDSVDS_2Handler(
    network_NTW_Signal_HandlerFunc_t HandlerPtr,
    void* contextPtr
)
{
le_event_HandlerRef_t lEvtHdl = NULL;
LE_ASSERT((HandlerPtr) != NULL);
// Create an event Id
if (gEvtId_VDS_2== NULL)
{
    LE_INFO("network_AddNTW_NOTIFICATION_HS3_VIN_VDSVDS_2Handler : le_event_CreateId");
    gEvtId_VDS_2 = le_event_CreateId(EVT_ID_VDS_2, sizeof(network_NTW_Signal_HandlerFunc_t));
}
lEvtHdl = le_event_AddLayeredHandler(EVT_ID_VDS_2, gEvtId_VDS_2, onVDS_2,
        (void *) HandlerPtr);
if (contextPtr != NULL)
    le_event_SetContextPtr(lEvtHdl, contextPtr);

return ((network_NTW_NOTIFICATION_HS3_VIN_VDSVDS_2HandlerRef_t) lEvtHdl);
}

void LegatoServer::onVDS_2(void* pData, void* pfOnEvt) {
network_NTW_Signal_HandlerFunc_t lHandfunc = (network_NTW_Signal_HandlerFunc_t) pfOnEvt;
LE_ASSERT(pData!= NULL);   

if (lHandfunc == NULL) {
    LE_INFO("onVDS_2 : lHandfunc == NULL");
    return;
}
lHandfunc(NETWORK_NTW_RX_MSG_HS3_VIN_VDS_SIG_VDS_2, (const uint8_t*) pData, sizeof(network_NTW_Signal_HandlerFunc_t), le_event_GetContextPtr());
}

void LegatoServer::network_RemoveNTW_NOTIFICATION_HS3_VIN_VDSVDS_2Handler(network_NTW_NOTIFICATION_HS3_VIN_VDSVDS_2HandlerRef_t handlerRef)
{
 le_event_RemoveHandler((le_event_HandlerRef_t) handlerRef);
}

network_NTW_NOTIFICATION_HS3_VIN_VDSVDS_3HandlerRef_t LegatoServer::network_AddNTW_NOTIFICATION_HS3_VIN_VDSVDS_3Handler(
    network_NTW_Signal_HandlerFunc_t HandlerPtr,
    void* contextPtr
)
{
le_event_HandlerRef_t lEvtHdl = NULL;
LE_ASSERT((HandlerPtr) != NULL);
// Create an event Id
if (gEvtId_VDS_3== NULL)
{
    LE_INFO("network_AddNTW_NOTIFICATION_HS3_VIN_VDSVDS_3Handler : le_event_CreateId");
    gEvtId_VDS_3 = le_event_CreateId(EVT_ID_VDS_3, sizeof(network_NTW_Signal_HandlerFunc_t));
}
lEvtHdl = le_event_AddLayeredHandler(EVT_ID_VDS_3, gEvtId_VDS_3, onVDS_3,
        (void *) HandlerPtr);
if (contextPtr != NULL)
    le_event_SetContextPtr(lEvtHdl, contextPtr);

return ((network_NTW_NOTIFICATION_HS3_VIN_VDSVDS_3HandlerRef_t) lEvtHdl);
}

void LegatoServer::onVDS_3(void* pData, void* pfOnEvt) {
network_NTW_Signal_HandlerFunc_t lHandfunc = (network_NTW_Signal_HandlerFunc_t) pfOnEvt;
LE_ASSERT(pData!= NULL);   

if (lHandfunc == NULL) {
    LE_INFO("onVDS_3 : lHandfunc == NULL");
    return;
}
lHandfunc(NETWORK_NTW_RX_MSG_HS3_VIN_VDS_SIG_VDS_3, (const uint8_t*) pData, sizeof(network_NTW_Signal_HandlerFunc_t), le_event_GetContextPtr());
}

void LegatoServer::network_RemoveNTW_NOTIFICATION_HS3_VIN_VDSVDS_3Handler(network_NTW_NOTIFICATION_HS3_VIN_VDSVDS_3HandlerRef_t handlerRef)
{
 le_event_RemoveHandler((le_event_HandlerRef_t) handlerRef);
}

network_NTW_NOTIFICATION_HS3_VIN_VDSVDS_4HandlerRef_t LegatoServer::network_AddNTW_NOTIFICATION_HS3_VIN_VDSVDS_4Handler(
    network_NTW_Signal_HandlerFunc_t HandlerPtr,
    void* contextPtr
)
{
le_event_HandlerRef_t lEvtHdl = NULL;
LE_ASSERT((HandlerPtr) != NULL);
// Create an event Id
if (gEvtId_VDS_4== NULL)
{
    LE_INFO("network_AddNTW_NOTIFICATION_HS3_VIN_VDSVDS_4Handler : le_event_CreateId");
    gEvtId_VDS_4 = le_event_CreateId(EVT_ID_VDS_4, sizeof(network_NTW_Signal_HandlerFunc_t));
}
lEvtHdl = le_event_AddLayeredHandler(EVT_ID_VDS_4, gEvtId_VDS_4, onVDS_4,
        (void *) HandlerPtr);
if (contextPtr != NULL)
    le_event_SetContextPtr(lEvtHdl, contextPtr);

return ((network_NTW_NOTIFICATION_HS3_VIN_VDSVDS_4HandlerRef_t) lEvtHdl);
}

void LegatoServer::onVDS_4(void* pData, void* pfOnEvt) {
network_NTW_Signal_HandlerFunc_t lHandfunc = (network_NTW_Signal_HandlerFunc_t) pfOnEvt;
LE_ASSERT(pData!= NULL);   

if (lHandfunc == NULL) {
    LE_INFO("onVDS_4 : lHandfunc == NULL");
    return;
}
lHandfunc(NETWORK_NTW_RX_MSG_HS3_VIN_VDS_SIG_VDS_4, (const uint8_t*) pData, sizeof(network_NTW_Signal_HandlerFunc_t), le_event_GetContextPtr());
}

void LegatoServer::network_RemoveNTW_NOTIFICATION_HS3_VIN_VDSVDS_4Handler(network_NTW_NOTIFICATION_HS3_VIN_VDSVDS_4HandlerRef_t handlerRef)
{
 le_event_RemoveHandler((le_event_HandlerRef_t) handlerRef);
}

network_NTW_NOTIFICATION_HS3_VIN_VDSVDS_5HandlerRef_t LegatoServer::network_AddNTW_NOTIFICATION_HS3_VIN_VDSVDS_5Handler(
    network_NTW_Signal_HandlerFunc_t HandlerPtr,
    void* contextPtr
)
{
le_event_HandlerRef_t lEvtHdl = NULL;
LE_ASSERT((HandlerPtr) != NULL);
// Create an event Id
if (gEvtId_VDS_5== NULL)
{
    LE_INFO("network_AddNTW_NOTIFICATION_HS3_VIN_VDSVDS_5Handler : le_event_CreateId");
    gEvtId_VDS_5 = le_event_CreateId(EVT_ID_VDS_5, sizeof(network_NTW_Signal_HandlerFunc_t));
}
lEvtHdl = le_event_AddLayeredHandler(EVT_ID_VDS_5, gEvtId_VDS_5, onVDS_5,
        (void *) HandlerPtr);
if (contextPtr != NULL)
    le_event_SetContextPtr(lEvtHdl, contextPtr);

return ((network_NTW_NOTIFICATION_HS3_VIN_VDSVDS_5HandlerRef_t) lEvtHdl);
}

void LegatoServer::onVDS_5(void* pData, void* pfOnEvt) {
network_NTW_Signal_HandlerFunc_t lHandfunc = (network_NTW_Signal_HandlerFunc_t) pfOnEvt;
LE_ASSERT(pData!= NULL);   

if (lHandfunc == NULL) {
    LE_INFO("onVDS_5 : lHandfunc == NULL");
    return;
}
lHandfunc(NETWORK_NTW_RX_MSG_HS3_VIN_VDS_SIG_VDS_5, (const uint8_t*) pData, sizeof(network_NTW_Signal_HandlerFunc_t), le_event_GetContextPtr());
}

void LegatoServer::network_RemoveNTW_NOTIFICATION_HS3_VIN_VDSVDS_5Handler(network_NTW_NOTIFICATION_HS3_VIN_VDSVDS_5HandlerRef_t handlerRef)
{
 le_event_RemoveHandler((le_event_HandlerRef_t) handlerRef);
}

network_NTW_NOTIFICATION_HS3_VIN_VDSVDS_6HandlerRef_t LegatoServer::network_AddNTW_NOTIFICATION_HS3_VIN_VDSVDS_6Handler(
    network_NTW_Signal_HandlerFunc_t HandlerPtr,
    void* contextPtr
)
{
le_event_HandlerRef_t lEvtHdl = NULL;
LE_ASSERT((HandlerPtr) != NULL);
// Create an event Id
if (gEvtId_VDS_6== NULL)
{
    LE_INFO("network_AddNTW_NOTIFICATION_HS3_VIN_VDSVDS_6Handler : le_event_CreateId");
    gEvtId_VDS_6 = le_event_CreateId(EVT_ID_VDS_6, sizeof(network_NTW_Signal_HandlerFunc_t));
}
lEvtHdl = le_event_AddLayeredHandler(EVT_ID_VDS_6, gEvtId_VDS_6, onVDS_6,
        (void *) HandlerPtr);
if (contextPtr != NULL)
    le_event_SetContextPtr(lEvtHdl, contextPtr);

return ((network_NTW_NOTIFICATION_HS3_VIN_VDSVDS_6HandlerRef_t) lEvtHdl);
}

void LegatoServer::onVDS_6(void* pData, void* pfOnEvt) {
network_NTW_Signal_HandlerFunc_t lHandfunc = (network_NTW_Signal_HandlerFunc_t) pfOnEvt;
LE_ASSERT(pData!= NULL);   

if (lHandfunc == NULL) {
    LE_INFO("onVDS_6 : lHandfunc == NULL");
    return;
}
lHandfunc(NETWORK_NTW_RX_MSG_HS3_VIN_VDS_SIG_VDS_6, (const uint8_t*) pData, sizeof(network_NTW_Signal_HandlerFunc_t), le_event_GetContextPtr());
}

void LegatoServer::network_RemoveNTW_NOTIFICATION_HS3_VIN_VDSVDS_6Handler(network_NTW_NOTIFICATION_HS3_VIN_VDSVDS_6HandlerRef_t handlerRef)
{
 le_event_RemoveHandler((le_event_HandlerRef_t) handlerRef);
}

network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR2DHandlerRef_t LegatoServer::network_AddNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR2DHandler(
    network_NTW_Signal_HandlerFunc_t HandlerPtr,
    void* contextPtr
)
{
le_event_HandlerRef_t lEvtHdl = NULL;
LE_ASSERT((HandlerPtr) != NULL);
// Create an event Id
if (gEvtId_Bouc_Ceint_AR2D== NULL)
{
    LE_INFO("network_AddNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR2DHandler : le_event_CreateId");
    gEvtId_Bouc_Ceint_AR2D = le_event_CreateId(EVT_ID_BOUC_CEINT_AR2D, sizeof(network_NTW_Signal_HandlerFunc_t));
}
lEvtHdl = le_event_AddLayeredHandler(EVT_ID_BOUC_CEINT_AR2D, gEvtId_Bouc_Ceint_AR2D, onBouc_Ceint_AR2D,
        (void *) HandlerPtr);
if (contextPtr != NULL)
    le_event_SetContextPtr(lEvtHdl, contextPtr);

return ((network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR2DHandlerRef_t) lEvtHdl);
}

void LegatoServer::onBouc_Ceint_AR2D(void* pData, void* pfOnEvt) {
network_NTW_Signal_HandlerFunc_t lHandfunc = (network_NTW_Signal_HandlerFunc_t) pfOnEvt;
LE_ASSERT(pData!= NULL);   

if (lHandfunc == NULL) {
    LE_INFO("onBouc_Ceint_AR2D : lHandfunc == NULL");
    return;
}
lHandfunc(NETWORK_NTW_RX_MSG_HS3_CDE_BSRF_12_SIG_BOUC_CEINT_AR2D, (const uint8_t*) pData, sizeof(network_NTW_Signal_HandlerFunc_t), le_event_GetContextPtr());
}

void LegatoServer::network_RemoveNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR2DHandler(network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR2DHandlerRef_t handlerRef)
{
 le_event_RemoveHandler((le_event_HandlerRef_t) handlerRef);
}

network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR2GHandlerRef_t LegatoServer::network_AddNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR2GHandler(
    network_NTW_Signal_HandlerFunc_t HandlerPtr,
    void* contextPtr
)
{
le_event_HandlerRef_t lEvtHdl = NULL;
LE_ASSERT((HandlerPtr) != NULL);
// Create an event Id
if (gEvtId_Bouc_Ceint_AR2G== NULL)
{
    LE_INFO("network_AddNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR2GHandler : le_event_CreateId");
    gEvtId_Bouc_Ceint_AR2G = le_event_CreateId(EVT_ID_BOUC_CEINT_AR2G, sizeof(network_NTW_Signal_HandlerFunc_t));
}
lEvtHdl = le_event_AddLayeredHandler(EVT_ID_BOUC_CEINT_AR2G, gEvtId_Bouc_Ceint_AR2G, onBouc_Ceint_AR2G,
        (void *) HandlerPtr);
if (contextPtr != NULL)
    le_event_SetContextPtr(lEvtHdl, contextPtr);

return ((network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR2GHandlerRef_t) lEvtHdl);
}

void LegatoServer::onBouc_Ceint_AR2G(void* pData, void* pfOnEvt) {
network_NTW_Signal_HandlerFunc_t lHandfunc = (network_NTW_Signal_HandlerFunc_t) pfOnEvt;
LE_ASSERT(pData!= NULL);   

if (lHandfunc == NULL) {
    LE_INFO("onBouc_Ceint_AR2G : lHandfunc == NULL");
    return;
}
lHandfunc(NETWORK_NTW_RX_MSG_HS3_CDE_BSRF_12_SIG_BOUC_CEINT_AR2G, (const uint8_t*) pData, sizeof(network_NTW_Signal_HandlerFunc_t), le_event_GetContextPtr());
}

void LegatoServer::network_RemoveNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR2GHandler(network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR2GHandlerRef_t handlerRef)
{
 le_event_RemoveHandler((le_event_HandlerRef_t) handlerRef);
}

network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR2MILHandlerRef_t LegatoServer::network_AddNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR2MILHandler(
    network_NTW_Signal_HandlerFunc_t HandlerPtr,
    void* contextPtr
)
{
le_event_HandlerRef_t lEvtHdl = NULL;
LE_ASSERT((HandlerPtr) != NULL);
// Create an event Id
if (gEvtId_Bouc_Ceint_AR2MIL== NULL)
{
    LE_INFO("network_AddNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR2MILHandler : le_event_CreateId");
    gEvtId_Bouc_Ceint_AR2MIL = le_event_CreateId(EVT_ID_BOUC_CEINT_AR2MIL, sizeof(network_NTW_Signal_HandlerFunc_t));
}
lEvtHdl = le_event_AddLayeredHandler(EVT_ID_BOUC_CEINT_AR2MIL, gEvtId_Bouc_Ceint_AR2MIL, onBouc_Ceint_AR2MIL,
        (void *) HandlerPtr);
if (contextPtr != NULL)
    le_event_SetContextPtr(lEvtHdl, contextPtr);

return ((network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR2MILHandlerRef_t) lEvtHdl);
}

void LegatoServer::onBouc_Ceint_AR2MIL(void* pData, void* pfOnEvt) {
network_NTW_Signal_HandlerFunc_t lHandfunc = (network_NTW_Signal_HandlerFunc_t) pfOnEvt;
LE_ASSERT(pData!= NULL);   

if (lHandfunc == NULL) {
    LE_INFO("onBouc_Ceint_AR2MIL : lHandfunc == NULL");
    return;
}
lHandfunc(NETWORK_NTW_RX_MSG_HS3_CDE_BSRF_12_SIG_BOUC_CEINT_AR2MIL, (const uint8_t*) pData, sizeof(network_NTW_Signal_HandlerFunc_t), le_event_GetContextPtr());
}

void LegatoServer::network_RemoveNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR2MILHandler(network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR2MILHandlerRef_t handlerRef)
{
 le_event_RemoveHandler((le_event_HandlerRef_t) handlerRef);
}

network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_CONDHandlerRef_t LegatoServer::network_AddNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_CONDHandler(
    network_NTW_Signal_HandlerFunc_t HandlerPtr,
    void* contextPtr
)
{
le_event_HandlerRef_t lEvtHdl = NULL;
LE_ASSERT((HandlerPtr) != NULL);
// Create an event Id
if (gEvtId_Bouc_Ceint_COND== NULL)
{
    LE_INFO("network_AddNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_CONDHandler : le_event_CreateId");
    gEvtId_Bouc_Ceint_COND = le_event_CreateId(EVT_ID_BOUC_CEINT_COND, sizeof(network_NTW_Signal_HandlerFunc_t));
}
lEvtHdl = le_event_AddLayeredHandler(EVT_ID_BOUC_CEINT_COND, gEvtId_Bouc_Ceint_COND, onBouc_Ceint_COND,
        (void *) HandlerPtr);
if (contextPtr != NULL)
    le_event_SetContextPtr(lEvtHdl, contextPtr);

return ((network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_CONDHandlerRef_t) lEvtHdl);
}

void LegatoServer::onBouc_Ceint_COND(void* pData, void* pfOnEvt) {
network_NTW_Signal_HandlerFunc_t lHandfunc = (network_NTW_Signal_HandlerFunc_t) pfOnEvt;
LE_ASSERT(pData!= NULL);   

if (lHandfunc == NULL) {
    LE_INFO("onBouc_Ceint_COND : lHandfunc == NULL");
    return;
}
lHandfunc(NETWORK_NTW_RX_MSG_HS3_CDE_BSRF_12_SIG_BOUC_CEINT_COND, (const uint8_t*) pData, sizeof(network_NTW_Signal_HandlerFunc_t), le_event_GetContextPtr());
}

void LegatoServer::network_RemoveNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_CONDHandler(network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_CONDHandlerRef_t handlerRef)
{
 le_event_RemoveHandler((le_event_HandlerRef_t) handlerRef);
}

network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_PASSHandlerRef_t LegatoServer::network_AddNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_PASSHandler(
    network_NTW_Signal_HandlerFunc_t HandlerPtr,
    void* contextPtr
)
{
le_event_HandlerRef_t lEvtHdl = NULL;
LE_ASSERT((HandlerPtr) != NULL);
// Create an event Id
if (gEvtId_Bouc_Ceint_PASS== NULL)
{
    LE_INFO("network_AddNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_PASSHandler : le_event_CreateId");
    gEvtId_Bouc_Ceint_PASS = le_event_CreateId(EVT_ID_BOUC_CEINT_PASS, sizeof(network_NTW_Signal_HandlerFunc_t));
}
lEvtHdl = le_event_AddLayeredHandler(EVT_ID_BOUC_CEINT_PASS, gEvtId_Bouc_Ceint_PASS, onBouc_Ceint_PASS,
        (void *) HandlerPtr);
if (contextPtr != NULL)
    le_event_SetContextPtr(lEvtHdl, contextPtr);

return ((network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_PASSHandlerRef_t) lEvtHdl);
}

void LegatoServer::onBouc_Ceint_PASS(void* pData, void* pfOnEvt) {
network_NTW_Signal_HandlerFunc_t lHandfunc = (network_NTW_Signal_HandlerFunc_t) pfOnEvt;
LE_ASSERT(pData!= NULL);   

if (lHandfunc == NULL) {
    LE_INFO("onBouc_Ceint_PASS : lHandfunc == NULL");
    return;
}
lHandfunc(NETWORK_NTW_RX_MSG_HS3_CDE_BSRF_12_SIG_BOUC_CEINT_PASS, (const uint8_t*) pData, sizeof(network_NTW_Signal_HandlerFunc_t), le_event_GetContextPtr());
}

void LegatoServer::network_RemoveNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_PASSHandler(network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_PASSHandlerRef_t handlerRef)
{
 le_event_RemoveHandler((le_event_HandlerRef_t) handlerRef);
}

network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR3DHandlerRef_t LegatoServer::network_AddNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR3DHandler(
    network_NTW_Signal_HandlerFunc_t HandlerPtr,
    void* contextPtr
)
{
le_event_HandlerRef_t lEvtHdl = NULL;
LE_ASSERT((HandlerPtr) != NULL);
// Create an event Id
if (gEvtId_Bouc_Ceint_AR3D== NULL)
{
    LE_INFO("network_AddNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR3DHandler : le_event_CreateId");
    gEvtId_Bouc_Ceint_AR3D = le_event_CreateId(EVT_ID_BOUC_CEINT_AR3D, sizeof(network_NTW_Signal_HandlerFunc_t));
}
lEvtHdl = le_event_AddLayeredHandler(EVT_ID_BOUC_CEINT_AR3D, gEvtId_Bouc_Ceint_AR3D, onBouc_Ceint_AR3D,
        (void *) HandlerPtr);
if (contextPtr != NULL)
    le_event_SetContextPtr(lEvtHdl, contextPtr);

return ((network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR3DHandlerRef_t) lEvtHdl);
}

void LegatoServer::onBouc_Ceint_AR3D(void* pData, void* pfOnEvt) {
network_NTW_Signal_HandlerFunc_t lHandfunc = (network_NTW_Signal_HandlerFunc_t) pfOnEvt;
LE_ASSERT(pData!= NULL);   

if (lHandfunc == NULL) {
    LE_INFO("onBouc_Ceint_AR3D : lHandfunc == NULL");
    return;
}
lHandfunc(NETWORK_NTW_RX_MSG_HS3_CDE_BSRF_12_SIG_BOUC_CEINT_AR3D, (const uint8_t*) pData, sizeof(network_NTW_Signal_HandlerFunc_t), le_event_GetContextPtr());
}

void LegatoServer::network_RemoveNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR3DHandler(network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR3DHandlerRef_t handlerRef)
{
 le_event_RemoveHandler((le_event_HandlerRef_t) handlerRef);
}

network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR3GHandlerRef_t LegatoServer::network_AddNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR3GHandler(
    network_NTW_Signal_HandlerFunc_t HandlerPtr,
    void* contextPtr
)
{
le_event_HandlerRef_t lEvtHdl = NULL;
LE_ASSERT((HandlerPtr) != NULL);
// Create an event Id
if (gEvtId_Bouc_Ceint_AR3G== NULL)
{
    LE_INFO("network_AddNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR3GHandler : le_event_CreateId");
    gEvtId_Bouc_Ceint_AR3G = le_event_CreateId(EVT_ID_BOUC_CEINT_AR3G, sizeof(network_NTW_Signal_HandlerFunc_t));
}
lEvtHdl = le_event_AddLayeredHandler(EVT_ID_BOUC_CEINT_AR3G, gEvtId_Bouc_Ceint_AR3G, onBouc_Ceint_AR3G,
        (void *) HandlerPtr);
if (contextPtr != NULL)
    le_event_SetContextPtr(lEvtHdl, contextPtr);

return ((network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR3GHandlerRef_t) lEvtHdl);
}

void LegatoServer::onBouc_Ceint_AR3G(void* pData, void* pfOnEvt) {
network_NTW_Signal_HandlerFunc_t lHandfunc = (network_NTW_Signal_HandlerFunc_t) pfOnEvt;
LE_ASSERT(pData!= NULL);   

if (lHandfunc == NULL) {
    LE_INFO("onBouc_Ceint_AR3G : lHandfunc == NULL");
    return;
}
lHandfunc(NETWORK_NTW_RX_MSG_HS3_CDE_BSRF_12_SIG_BOUC_CEINT_AR3G, (const uint8_t*) pData, sizeof(network_NTW_Signal_HandlerFunc_t), le_event_GetContextPtr());
}

void LegatoServer::network_RemoveNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR3GHandler(network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR3GHandlerRef_t handlerRef)
{
 le_event_RemoveHandler((le_event_HandlerRef_t) handlerRef);
}

network_NTW_COMM_Synchronize_ChangeHandlerRef_t LegatoServer::network_AddNTW_COMM_Synchronize_ChangeHandler(
        network_NTW_Synchronize_Change_HandlerFunc_t HandlerPtr,
        void* contextPtr
) 
{
le_event_HandlerRef_t lEvtHdl = NULL;
LE_ASSERT((HandlerPtr) != NULL);
// Create an event Id
if (gEvtId_Synchronize_ChangeHandler== NULL)
{
    LE_INFO("network_AddNTW_COMM_Synchronize_ChangeHandler : le_event_CreateId");
    gEvtId_Synchronize_ChangeHandler = le_event_CreateId(EVT_ID_Synchronize_ChangeHandler, sizeof(network_NTW_Synchronize_Change_HandlerFunc_t));
}
lEvtHdl = le_event_AddLayeredHandler(EVT_ID_Synchronize_ChangeHandler, gEvtId_Synchronize_ChangeHandler, onSynchronize_ChangeHandler,
        (void *) HandlerPtr);
if (contextPtr != NULL)
    le_event_SetContextPtr(lEvtHdl, contextPtr);

return ((network_NTW_COMM_Synchronize_ChangeHandlerRef_t) lEvtHdl);
}

void LegatoServer::onSynchronize_ChangeHandler(void* pData, void* pfOnEvt) 
{
    network_NTW_Synchronize_Change_HandlerFunc_t lHandfunc = (network_NTW_Synchronize_Change_HandlerFunc_t) pfOnEvt;
    LE_ASSERT(pData!= NULL);   

    if (lHandfunc == NULL) 
    {
        LE_INFO("onSynchronize_ChangeHandler : lHandfunc == NULL");
        return;
    }

    if( pData != nullptr && pfOnEvt != nullptr)
    {
        lHandfunc(LegatoServer::m_sync, le_event_GetContextPtr());
    }
    else
    {
        // No handler will be registered
        return;
    }
//lHandfunc(NETWORK_NTW_RX_MSG_HS3_CDE_BSRF_12_SIG_BOUC_CEINT_AR3G, (const uint8_t*) pData, sizeof(network_NTW_Signal_HandlerFunc_t), le_event_GetContextPtr());
}

void LegatoServer::network_RemoveNTW_COMM_Synchronize_ChangeHandler(
        network_NTW_COMM_Synchronize_ChangeHandlerRef_t handlerRef
)
{
    le_event_RemoveHandler((le_event_HandlerRef_t) handlerRef);
}

network_NTW_COMM_SynchronizedHandlerRef_t LegatoServer::network_AddNTW_COMM_SynchronizedHandler(
        network_NTW_Synchronized_HandlerFunc_t HandlerPtr,
        void* contextPtr
)
{
le_event_HandlerRef_t lEvtHdl = NULL;
LE_ASSERT((HandlerPtr) != NULL);
// Create an event Id
if (gEvtId_SynchronizedHandler== NULL)
{
    LE_INFO("network_AddNTW_COMM_SynchronizedHandler : le_event_CreateId");
    gEvtId_SynchronizedHandler = le_event_CreateId(EVT_ID_SynchronizedHandler, sizeof(network_NTW_Synchronized_HandlerFunc_t));
}
lEvtHdl = le_event_AddLayeredHandler(EVT_ID_SynchronizedHandler, gEvtId_Synchronize_ChangeHandler, onSynchronizedHandler,
        (void *) HandlerPtr);
if (contextPtr != NULL)
    le_event_SetContextPtr(lEvtHdl, contextPtr);

return ((network_NTW_COMM_SynchronizedHandlerRef_t) lEvtHdl);
}

void LegatoServer::onSynchronizedHandler(void* pData, void* pfOnEvt) 
{
network_NTW_Synchronized_HandlerFunc_t lHandfunc = (network_NTW_Synchronized_HandlerFunc_t) pfOnEvt;
LE_ASSERT(pData!= NULL);   

if (lHandfunc == NULL) {
    LE_INFO("onSynchronizedHandler : lHandfunc == NULL");
    return;
}

  
 if( pData != nullptr && pfOnEvt != nullptr)
    {
    	    lHandfunc(le_event_GetContextPtr());
    }
    else
    {
    	// No handler will be registered
    	return;
    }
//lHandfunc(NETWORK_NTW_RX_MSG_HS3_CDE_BSRF_12_SIG_BOUC_CEINT_AR3G, (const uint8_t*) pData, sizeof(network_NTW_Signal_HandlerFunc_t), le_event_GetContextPtr());
}

void LegatoServer::network_RemoveNTW_COMM_SynchronizedHandler(
        network_NTW_COMM_SynchronizedHandlerRef_t handlerRef
)
{
    le_event_RemoveHandler((le_event_HandlerRef_t) handlerRef);
}

network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AVMILHandlerRef_t LegatoServer::network_AddNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AVMILHandler(
    network_NTW_Signal_HandlerFunc_t HandlerPtr,
    void* contextPtr
)
{
le_event_HandlerRef_t lEvtHdl = NULL;
LE_ASSERT((HandlerPtr) != NULL);
// Create an event Id
if (gEvtId_Bouc_Ceint_AVMIL== NULL)
{
    LE_INFO("network_AddNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AVMILHandler : le_event_CreateId");
    gEvtId_Bouc_Ceint_AVMIL = le_event_CreateId(EVT_ID_BOUC_CEINT_AVMIL, sizeof(network_NTW_Signal_HandlerFunc_t));
}
lEvtHdl = le_event_AddLayeredHandler(EVT_ID_BOUC_CEINT_AVMIL, gEvtId_Bouc_Ceint_AVMIL, onBouc_Ceint_AVMIL,
        (void *) HandlerPtr);
if (contextPtr != NULL)
    le_event_SetContextPtr(lEvtHdl, contextPtr);

return ((network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AVMILHandlerRef_t) lEvtHdl);
}

void LegatoServer::onBouc_Ceint_AVMIL(void* pData, void* pfOnEvt) {
network_NTW_Signal_HandlerFunc_t lHandfunc = (network_NTW_Signal_HandlerFunc_t) pfOnEvt;
LE_ASSERT(pData!= NULL);   

if (lHandfunc == NULL) {
    LE_INFO("onBouc_Ceint_AVMIL : lHandfunc == NULL");
    return;
}
lHandfunc(NETWORK_NTW_RX_MSG_HS3_CDE_BSRF_12_SIG_BOUC_CEINT_AVMIL, (const uint8_t*) pData, sizeof(network_NTW_Signal_HandlerFunc_t), le_event_GetContextPtr());
}

void LegatoServer::network_RemoveNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AVMILHandler(network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AVMILHandlerRef_t handlerRef)
{
 le_event_RemoveHandler((le_event_HandlerRef_t) handlerRef);
}

void LegatoServer::network_NTW_COMM_Receive_Signal_List(
    const network_NTW_RXSGN_Key_t* pSignalKeysPtr,
    size_t pSignalKeysSize,
    uint8_t* pSignalValuesPtr,
    size_t* pSignalValuesSizePtr)
{
    // Convert the input array of keys into a vector.
    std::vector<::NetworkManager::NetworkTypes::NTW_RXSGN_Key> signalKeys;
    for (size_t i = 0; i < pSignalKeysSize; ++i)
    {
        signalKeys.push_back((::NetworkManager::NetworkTypes::NTW_RXSGN_Key::Literal)pSignalKeysPtr[i]);
    }

    // Prepare a container to hold the evaluated signals.
    std::vector<NetworkManager::NetworkTypes::t_s_NTW_Signal> signalList;

    // Call the evaluation function on your lower-level API instance.
    // This function fills signalList based on the provided keys.
    m_ctrl->getCommonapiServer().evaluate_NTW_COMM_Receive_Signal_List(signalKeys, signalList);

    // Now, we need to aggregate all signal data into a contiguous output buffer.
    size_t totalDataSize = 0;
    for (const auto& signal : signalList)
    {
        totalDataSize += signal.getDataSize();
    }

    // Copy each signal's data sequentially into the provided buffer.
    size_t offset = 0;
    for (const auto& signal : signalList)
    {
        const std::vector<uint8_t>& data = signal.getData();
        if (!data.empty())
        {
            memcpy(pSignalValuesPtr + offset, data.data(), data.size());
            offset += data.size();
        }
    }
    // Set the total size of the output data.
    *pSignalValuesSizePtr = totalDataSize;
}

void LegatoServer::setNWSync(bool sync)
{
    if(sync)
    {
        LegatoServer::m_sync = 1;
    }
    else
        LegatoServer::m_sync = 0;
}

void LegatoServer::network_NTW_COMM_isSynchronized(uint8_t* pIsSynchronizedPtr)
{
    uint8_t syncValue;
    if(m_ctrl->getCommonapiClient().getNWSyncState())
        syncValue = 1;
    else
        syncValue = 0;

    LE_INFO("network_NTW_COMM_isSynchronized, Sync Value < %d > ",syncValue);    
    *pIsSynchronizedPtr = syncValue;
}

void LegatoServer::network_NTW_COMM_Receive_Signal(
    network_NTW_RXSGN_Key_t pSignalKey,
    uint8_t* pDataPtr,
    size_t* pDataSizePtr,
    network_NTW_COMM_Signal_Status_t* pStatusPtr)
{
    std::vector<uint8_t> lData;
    uint32_t lDataSize = 0;
    network_NTW_COMM_Signal_Status_t lStatus = NETWORK_NTW_COMM_NotValid;
    CommonAPI::CallStatus _internalCallStatus = CommonAPI::CallStatus::SUCCESS;

    NetworkManager::NetworkTypes::NTW_COMM_Signal_Status lNtwStat = ::NetworkManager::NetworkTypes::NTW_COMM_Signal_Status::NTW_COMM_NotValid;
    m_ctrl->getCommonapiServer().evaluate_NTW_COMM_Receive_Signal((::NetworkManager::NetworkTypes::NTW_RXSGN_Key::Literal)pSignalKey, lData, lDataSize, lNtwStat);

    if(lDataSize > 0)
    {
        memset(pDataPtr, 0, lDataSize);
        memcpy(pDataPtr, lData.data(), lDataSize);

        *pDataSizePtr = lDataSize;

        if(lNtwStat == ::NetworkManager::NetworkTypes::NTW_COMM_Signal_Status::NTW_COMM_Valid)
        {
            * pStatusPtr = NETWORK_NTW_COMM_Valid;            
        }
    }

}

void LegatoServer::network_NTW_COMM_Register_Signal(const network_NTW_RXSGN_Key_t* pSignalKeysPtr,size_t pSignalKeysSize)
{
    std::vector<::NetworkManager::NetworkTypes::NTW_RXSGN_Key> signalKeys;
    for (size_t i = 0; i < pSignalKeysSize; ++i)
    {
        signalKeys.push_back((::NetworkManager::NetworkTypes::NTW_RXSGN_Key::Literal)pSignalKeysPtr[i]);
        LE_INFO("network_NTW_COMM_Register_Signal, signal key < %d > ",(::NetworkManager::NetworkTypes::NTW_RXSGN_Key::Literal)pSignalKeysPtr[i]);   
    }
    m_ctrl->getCommonapiServer().evaluate_NTW_COMM_Register_Signal(signalKeys);
 }


void LegatoServer::network_NTW_COMM_UnRegister_Signal(const network_NTW_RXSGN_Key_t* pSignalKeysPtr,size_t pSignalKeysSize)
{
    std::vector<::NetworkManager::NetworkTypes::NTW_RXSGN_Key> SignalKeys;
    for (size_t i = 0; i < pSignalKeysSize; ++i)
    {
        SignalKeys.push_back((::NetworkManager::NetworkTypes::NTW_RXSGN_Key::Literal)pSignalKeysPtr[i]);
        LE_INFO("network_NTW_COMM_UnRegister_Signal, signal key < %d > ",(::NetworkManager::NetworkTypes::NTW_RXSGN_Key::Literal)pSignalKeysPtr[i]);
    }
    m_ctrl->getCommonapiServer().evaluate_NTW_COMM_UnRegister_Signal(SignalKeys);
}


network_NTW_NOTIFICATION_SC_INFO_BCM_442hKEY_POSHandlerRef_t LegatoServer::network_AddNTW_NOTIFICATION_SC_INFO_BCM_442hKEY_POSHandler(
    network_NTW_Signal_HandlerFunc_t HandlerPtr,
    void* contextPtr
)
{
le_event_HandlerRef_t lEvtHdl = NULL;
LE_ASSERT((HandlerPtr) != NULL);
// Create an event Id
if (gEvtId_442hKEY_POS== NULL)
{
    LE_INFO("network_AddNTW_NOTIFICATION_SC_INFO_BCM_442hKEY_POSHandler : le_event_CreateId");
    gEvtId_442hKEY_POS = le_event_CreateId(EVT_ID_442hKEY_POS, sizeof(network_NTW_Signal_HandlerFunc_t));
}
lEvtHdl = le_event_AddLayeredHandler(EVT_ID_442hKEY_POS, gEvtId_442hKEY_POS, on442hKEY_POS,
        (void *) HandlerPtr);
if (contextPtr != NULL)
    le_event_SetContextPtr(lEvtHdl, contextPtr);

return ((network_NTW_NOTIFICATION_SC_INFO_BCM_442hKEY_POSHandlerRef_t) lEvtHdl);
}

void LegatoServer::on442hKEY_POS(void* pData, void* pfOnEvt) {
network_NTW_Signal_HandlerFunc_t lHandfunc = (network_NTW_Signal_HandlerFunc_t) pfOnEvt;
LE_ASSERT(pData!= NULL);   

if (lHandfunc == NULL) {
    LE_INFO("on442hKEY_POS : lHandfunc == NULL");
    return;
}
lHandfunc(NETWORK_NTW_RX_MSG_SC_INFO_BCM_442h_SIG_KEY_POS, (const uint8_t*) pData, sizeof(network_NTW_Signal_HandlerFunc_t), le_event_GetContextPtr());
}

void LegatoServer::network_RemoveNTW_NOTIFICATION_SC_INFO_BCM_442hKEY_POSHandler(network_NTW_NOTIFICATION_SC_INFO_BCM_442hKEY_POSHandlerRef_t handlerRef)
{
 le_event_RemoveHandler((le_event_HandlerRef_t) handlerRef);
}