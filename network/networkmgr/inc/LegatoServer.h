/*
 * C_LEGATO_IMP.h
 */

#pragma once

#include <cstdint>
#include "C_LEGATO_SERVER_GEN.h"
#include "legato.h"
#include "C_COMMONAPI_SERVER_NetworkAPI_IMP.h"
#include "C_COMMONAPI_CLIENT_IMP.h"



class C_CONTROLLER_IMP;
#define NETWORK_LE_MAX_DATA_SIZE 72



class LegatoServer: public C_LEGATO_SERVER_GEN {

public:
    static uint8_t m_sync;
	LegatoServer(C_CONTROLLER_IMP* p_ctrl);
	virtual ~LegatoServer();
	void broadcastSLIEvent(std::vector<uint8_t> payload);
    void broadcastEcallCrashEvent(std::vector<uint8_t> payload);
    void broadcastCrash_MAX_Delta_VXEvent(std::vector<uint8_t> payload);
    void broadcastCrash_MAX_Delta_VYEvent(std::vector<uint8_t> payload);
    void broadcastCrash_MAX_Delta_V_RANGEEvent(std::vector<uint8_t> payload);
    void broadcastFault_Puls_Cnt_FLEvent(std::vector<uint8_t> payload);
    void broadcastFault_Puls_Cnt_FREvent(std::vector<uint8_t> payload);
    void broadcastFault_Puls_Cnt_RLEvent(std::vector<uint8_t> payload);
    void broadcastFault_Puls_Cnt_RREvent(std::vector<uint8_t> payload);
    void broadcastPuls_Cnt_Wheel_FLEvent(std::vector<uint8_t> payload);
    void broadcastPuls_Cnt_Wheel_FREvent(std::vector<uint8_t> payload);
    void broadcastPuls_Cnt_Wheel_RLEvent(std::vector<uint8_t> payload);
    void broadcastPuls_Cnt_Wheel_RREvent(std::vector<uint8_t> payload);
    void broadcastKM_TotalEvent(std::vector<uint8_t> payload);
    void broadcastETAT_MAEvent(std::vector<uint8_t> payload);
    void broadcastVDS_1Event(std::vector<uint8_t> payload);
    void broadcastVDS_2Event(std::vector<uint8_t> payload);
    void broadcastVDS_3Event(std::vector<uint8_t> payload);
    void broadcastVDS_4Event(std::vector<uint8_t> payload);
    void broadcastVDS_5Event(std::vector<uint8_t> payload);
    void broadcastVDS_6Event(std::vector<uint8_t> payload);
    void broadcastBouc_Ceint_AR2DEvent(std::vector<uint8_t> payload);
    void broadcastBouc_Ceint_AR2GEvent(std::vector<uint8_t> payload);
    void broadcastBouc_Ceint_AR2MILEvent(std::vector<uint8_t> payload);
    void broadcastBouc_Ceint_CONDEvent(std::vector<uint8_t> payload);
    void broadcastBouc_Ceint_PASSEvent(std::vector<uint8_t> payload);
    void broadcastBouc_Ceint_AR3DEvent(std::vector<uint8_t> payload);
    void broadcastBouc_Ceint_AR3GEvent(std::vector<uint8_t> payload);
    void broadcastBouc_Ceint_AVMILEvent(std::vector<uint8_t> payload);
    void broadcast_442hKEY_POS_Event(std::vector<uint8_t> payload);
    void broadcast_Synchronize_ChangeHandler_Event(bool payload);
    void broadcast_SynchronizedHandler_Event();

	static le_event_Id_t  gEvtId_Princip_Sev;
	#define EVT_ID_PRINCIP_SEV "PRINCIP_SEV_SLI"

	static le_event_Id_t  gEvtId_Ecall_Crash;
	#define EVT_ID_ECALL_CRASH "ECALL_CRASH"

	static le_event_Id_t  gEvtId_Crash_Max_Delta_VX;
	#define EVT_ID_CRASH_MAX_DELTA_VX "CRASH_MAX_DELTA_VX"

	static le_event_Id_t  gEvtId_Crash_Max_Delta_VY;
	#define EVT_ID_CRASH_MAX_DELTA_VY "CRASH_MAX_DELTA_VY"

	static le_event_Id_t  gEvtId_Crash_Max_Delta_V_RANGE;
	#define EVT_ID_CRASH_MAX_DELTA_V_RANGE "CRASH_MAX_DELTA_V_RANGE"

	static le_event_Id_t  gEvtId_Fault_Puls_Cnt_FL;
	#define EVT_ID_FAULT_PULS_CNT_FL "FAULT_PULS_CNT_FL"

	static le_event_Id_t  gEvtId_Fault_Puls_Cnt_FR;
	#define EVT_ID_FAULT_PULS_CNT_FR "FAULT_PULS_CNT_FR"

	static le_event_Id_t  gEvtId_Fault_Puls_Cnt_RL;
	#define EVT_ID_FAULT_PULS_CNT_RL "FAULT_PULS_CNT_RL"

	static le_event_Id_t  gEvtId_Fault_Puls_Cnt_RR;
	#define EVT_ID_FAULT_PULS_CNT_RR "FAULT_PULS_CNT_RR"

	static le_event_Id_t  gEvtId_Puls_Cnt_Wheel_FL;
	#define EVT_ID_PULS_CNT_WHEEL_FL "PULS_CNT_WHEEL_FL"

	static le_event_Id_t  gEvtId_Puls_Cnt_Wheel_FR;
	#define EVT_ID_PULS_CNT_WHEEL_FR "PULS_CNT_WHEEL_FR"

	static le_event_Id_t  gEvtId_Puls_Cnt_Wheel_RL;
	#define EVT_ID_PULS_CNT_WHEEL_RL "PULS_CNT_WHEEL_RL"

	static le_event_Id_t  gEvtId_Puls_Cnt_Wheel_RR;
	#define EVT_ID_PULS_CNT_WHEEL_RR "PULS_CNT_WHEEL_RR"

	static le_event_Id_t  gEvtId_KM_Total;
	#define EVT_ID_KM_TOTAL "KM_TOTAL"

	static le_event_Id_t  gEvtId_ETAT_MA;
	#define EVT_ID_ETAT_MA "ETAT_MA"

	static le_event_Id_t  gEvtId_VDS_1;
	#define EVT_ID_VDS_1 "VDS_1"

	static le_event_Id_t  gEvtId_VDS_2;
	#define EVT_ID_VDS_2 "VDS_2"

	static le_event_Id_t  gEvtId_VDS_3;
	#define EVT_ID_VDS_3 "VDS_3"

	static le_event_Id_t  gEvtId_VDS_4;
	#define EVT_ID_VDS_4 "VDS_4"

	static le_event_Id_t  gEvtId_VDS_5;
	#define EVT_ID_VDS_5 "VDS_5"

	static le_event_Id_t  gEvtId_VDS_6;
	#define EVT_ID_VDS_6 "VDS_6"

	static le_event_Id_t  gEvtId_Bouc_Ceint_AR2D;
	#define EVT_ID_BOUC_CEINT_AR2D "BOUC_CEINT_AR2D"

	static le_event_Id_t  gEvtId_Bouc_Ceint_AR2G;
	#define EVT_ID_BOUC_CEINT_AR2G "BOUC_CEINT_AR2G"

	static le_event_Id_t  gEvtId_Bouc_Ceint_AR2MIL;
	#define EVT_ID_BOUC_CEINT_AR2MIL "BOUC_CEINT_AR2MIL"

	static le_event_Id_t  gEvtId_Bouc_Ceint_COND;
	#define EVT_ID_BOUC_CEINT_COND "BOUC_CEINT_COND"

	static le_event_Id_t  gEvtId_Bouc_Ceint_PASS;
	#define EVT_ID_BOUC_CEINT_PASS "BOUC_CEINT_PASS"

	static le_event_Id_t  gEvtId_Bouc_Ceint_AR3D;
	#define EVT_ID_BOUC_CEINT_AR3D "BOUC_CEINT_AR3D"

	static le_event_Id_t  gEvtId_Bouc_Ceint_AR3G;
	#define EVT_ID_BOUC_CEINT_AR3G "BOUC_CEINT_AR3G"

	static le_event_Id_t  gEvtId_Bouc_Ceint_AVMIL;
	#define EVT_ID_BOUC_CEINT_AVMIL "BOUC_CEINT_AVMIL"

    static le_event_Id_t  gEvtId_442hKEY_POS;
	#define EVT_ID_442hKEY_POS "442HKEY_POS"

    static le_event_Id_t gEvtId_Synchronize_ChangeHandler;
    #define EVT_ID_Synchronize_ChangeHandler "Synchronize_ChangeHandler"

    static le_event_Id_t gEvtId_SynchronizedHandler;
    #define EVT_ID_SynchronizedHandler "SynchronizedHandler"

    

	
	virtual void network_SLI_NTW_COMM_Send_Signal_List(
        const uint8_t* pSignalsPtr,
        size_t pSignalsSize
    );

	virtual void AdvertiseEvents() override;

	struct network_t_s_NTW_Signal                           //!< structure used in the network api interfaces
	{
		uint16_t SignalKey;                                 //!< signal key number
		uint8_t  Data[NETWORK_LE_MAX_DATA_SIZE];            //!< data array
		uint8_t  DataSize;                                  //!< data array size
		network_NTW_COMM_Signal_Status_t pStatus;           //!< signal status
	};

	virtual network_NTW_NOTIFICATION_HS3_DONNEES_BSI_LENTESETAT_PRINCIP_SEVHandlerRef_t network_AddNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTESETAT_PRINCIP_SEVHandler(
        network_NTW_Signal_HandlerFunc_t HandlerPtr,
        void* contextPtr
    ) override;
    virtual void network_RemoveNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTESETAT_PRINCIP_SEVHandler(
        network_NTW_NOTIFICATION_HS3_DONNEES_BSI_LENTESETAT_PRINCIP_SEVHandlerRef_t handlerRef
    ) override;
	static void onPrincip_SEV_SLI(void* pData, void* pfOnEvt);

	virtual network_NTW_NOTIFICATION_HS3_ETAT_INFO_CRASHECALL_CRASHHandlerRef_t network_AddNTW_NOTIFICATION_HS3_ETAT_INFO_CRASHECALL_CRASHHandler(
        network_NTW_Signal_HandlerFunc_t HandlerPtr,
        void* contextPtr
    )override;

	virtual void network_RemoveNTW_NOTIFICATION_HS3_ETAT_INFO_CRASHECALL_CRASHHandler(
        network_NTW_NOTIFICATION_HS3_ETAT_INFO_CRASHECALL_CRASHHandlerRef_t handlerRef
    )override;
	static void onCrashECALL_CRASH(void* pData, void* pfOnEvt);


	virtual network_NTW_NOTIFICATION_ETAT_INFO_CRASH_19CRASH_MAX_DELTA_VXHandlerRef_t network_AddNTW_NOTIFICATION_ETAT_INFO_CRASH_19CRASH_MAX_DELTA_VXHandler(
        network_NTW_Signal_HandlerFunc_t HandlerPtr,
        void* contextPtr
    );

	virtual void network_RemoveNTW_NOTIFICATION_ETAT_INFO_CRASH_19CRASH_MAX_DELTA_VXHandler(
        network_NTW_NOTIFICATION_ETAT_INFO_CRASH_19CRASH_MAX_DELTA_VXHandlerRef_t handlerRef
    )override;
	static void onCrash_Max_Delta_VX(void* pData, void* pfOnEvt);

	virtual network_NTW_NOTIFICATION_ETAT_INFO_CRASH_19CRASH_MAX_DELTA_VYHandlerRef_t network_AddNTW_NOTIFICATION_ETAT_INFO_CRASH_19CRASH_MAX_DELTA_VYHandler(
        network_NTW_Signal_HandlerFunc_t HandlerPtr,
        void* contextPtr
    );

	virtual void network_RemoveNTW_NOTIFICATION_ETAT_INFO_CRASH_19CRASH_MAX_DELTA_VYHandler(
        network_NTW_NOTIFICATION_ETAT_INFO_CRASH_19CRASH_MAX_DELTA_VYHandlerRef_t handlerRef
    )override;
	static void onCrash_Max_Delta_VY(void* pData, void* pfOnEvt);

	virtual network_NTW_NOTIFICATION_ETAT_INFO_CRASH_19CRASH_MAX_DELTA_V_RANGEHandlerRef_t network_AddNTW_NOTIFICATION_ETAT_INFO_CRASH_19CRASH_MAX_DELTA_V_RANGEHandler(
        network_NTW_Signal_HandlerFunc_t HandlerPtr,
        void* contextPtr
    );

	virtual void network_RemoveNTW_NOTIFICATION_ETAT_INFO_CRASH_19CRASH_MAX_DELTA_V_RANGEHandler(
        network_NTW_NOTIFICATION_ETAT_INFO_CRASH_19CRASH_MAX_DELTA_V_RANGEHandlerRef_t handlerRef
    )override;
	static void onCrash_Max_Delta_V_Range(void* pData, void* pfOnEvt);

	virtual network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_FLHandlerRef_t network_AddNTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_FLHandler(
        network_NTW_Signal_HandlerFunc_t HandlerPtr,
        void* contextPtr
    );
    
    virtual void network_RemoveNTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_FLHandler(
        network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_FLHandlerRef_t handlerRef
    )override;
	static void onFault_Puls_Cnt_FL(void* pData, void* pfOnEvt);

	virtual network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_FRHandlerRef_t network_AddNTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_FRHandler(
        network_NTW_Signal_HandlerFunc_t HandlerPtr,
        void* contextPtr
    );
    
    virtual void network_RemoveNTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_FRHandler(
        network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_FRHandlerRef_t handlerRef
    )override;
	static void onFault_Puls_Cnt_FR(void* pData, void* pfOnEvt);

	virtual network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_RLHandlerRef_t network_AddNTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_RLHandler(
        network_NTW_Signal_HandlerFunc_t HandlerPtr,
        void* contextPtr
    );
    
    virtual void network_RemoveNTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_RLHandler(
        network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_RLHandlerRef_t handlerRef
    )override;
	static void onFault_Puls_Cnt_RL(void* pData, void* pfOnEvt);


	virtual network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_RRHandlerRef_t network_AddNTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_RRHandler(
        network_NTW_Signal_HandlerFunc_t HandlerPtr,
        void* contextPtr
    );
    
    virtual void network_RemoveNTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_RRHandler(
        network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFFAULT_PULS_CNT_RRHandlerRef_t handlerRef
    )override;
	static void onFault_Puls_Cnt_RR(void* pData, void* pfOnEvt);


	virtual network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_FLHandlerRef_t network_AddNTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_FLHandler(
        network_NTW_Signal_HandlerFunc_t HandlerPtr,
        void* contextPtr
    );
    
    virtual void network_RemoveNTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_FLHandler(
        network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_FLHandlerRef_t handlerRef
    )override;

	static void onPuls_Cnt_Wheel_FL(void* pData, void* pfOnEvt);

	virtual network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_FRHandlerRef_t network_AddNTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_FRHandler(
        network_NTW_Signal_HandlerFunc_t HandlerPtr,
        void* contextPtr
    );
    
    virtual void network_RemoveNTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_FRHandler(
        network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_FRHandlerRef_t handlerRef
    )override;

	static void onPuls_Cnt_Wheel_FR(void* pData, void* pfOnEvt);


	virtual network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_RLHandlerRef_t network_AddNTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_RLHandler(
        network_NTW_Signal_HandlerFunc_t HandlerPtr,
        void* contextPtr
    );
    
    virtual void network_RemoveNTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_RLHandler(
        network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_RLHandlerRef_t handlerRef
    )override;

	static void onPuls_Cnt_Wheel_RL(void* pData, void* pfOnEvt);



	virtual network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_RRHandlerRef_t network_AddNTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_RRHandler(
        network_NTW_Signal_HandlerFunc_t HandlerPtr,
        void* contextPtr
    );
    
    virtual void network_RemoveNTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_RRHandler(
        network_NTW_NOTIFICATION_HS3_HS1_DYN_UCFPULS_CNT_WHEEL_RRHandlerRef_t handlerRef
    )override;

	static void onPuls_Cnt_Wheel_RR(void* pData, void* pfOnEvt);


	virtual network_NTW_NOTIFICATION_HS3_DONNEES_BSI_LENTESKM_TOTALHandlerRef_t network_AddNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTESKM_TOTALHandler(
        network_NTW_Signal_HandlerFunc_t HandlerPtr,
        void* contextPtr
    );
    
    virtual void network_RemoveNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTESKM_TOTALHandler(
        network_NTW_NOTIFICATION_HS3_DONNEES_BSI_LENTESKM_TOTALHandlerRef_t handlerRef
    )override;
	static void onKM_Total(void* pData, void* pfOnEvt);


	virtual network_NTW_NOTIFICATION_HS3_DONNEES_BSI_LENTESETAT_MAHandlerRef_t network_AddNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTESETAT_MAHandler(
        network_NTW_Signal_HandlerFunc_t HandlerPtr,
        void* contextPtr
    );
    virtual void network_RemoveNTW_NOTIFICATION_HS3_DONNEES_BSI_LENTESETAT_MAHandler(
        network_NTW_NOTIFICATION_HS3_DONNEES_BSI_LENTESETAT_MAHandlerRef_t handlerRef
    )override;
	static void onETAT_MA(void* pData, void* pfOnEvt);	
	
	virtual network_NTW_NOTIFICATION_HS3_VIN_VDSVDS_1HandlerRef_t network_AddNTW_NOTIFICATION_HS3_VIN_VDSVDS_1Handler(
        network_NTW_Signal_HandlerFunc_t HandlerPtr,
        void* contextPtr
    );
    
    virtual void network_RemoveNTW_NOTIFICATION_HS3_VIN_VDSVDS_1Handler(
        network_NTW_NOTIFICATION_HS3_VIN_VDSVDS_1HandlerRef_t handlerRef
    )override;
	static void onVDS_1(void* pData, void* pfOnEvt);

	virtual network_NTW_NOTIFICATION_HS3_VIN_VDSVDS_2HandlerRef_t network_AddNTW_NOTIFICATION_HS3_VIN_VDSVDS_2Handler(
        network_NTW_Signal_HandlerFunc_t HandlerPtr,
        void* contextPtr
    );
    virtual void network_RemoveNTW_NOTIFICATION_HS3_VIN_VDSVDS_2Handler(
        network_NTW_NOTIFICATION_HS3_VIN_VDSVDS_2HandlerRef_t handlerRef
    )override;
	static void onVDS_2(void* pData, void* pfOnEvt);

	virtual network_NTW_NOTIFICATION_HS3_VIN_VDSVDS_3HandlerRef_t network_AddNTW_NOTIFICATION_HS3_VIN_VDSVDS_3Handler(
        network_NTW_Signal_HandlerFunc_t HandlerPtr,
        void* contextPtr
    );
    virtual void network_RemoveNTW_NOTIFICATION_HS3_VIN_VDSVDS_3Handler(
        network_NTW_NOTIFICATION_HS3_VIN_VDSVDS_3HandlerRef_t handlerRef
    )override;
	static void onVDS_3(void* pData, void* pfOnEvt);

	virtual network_NTW_NOTIFICATION_HS3_VIN_VDSVDS_4HandlerRef_t network_AddNTW_NOTIFICATION_HS3_VIN_VDSVDS_4Handler(
        network_NTW_Signal_HandlerFunc_t HandlerPtr,
        void* contextPtr
    );
    virtual void network_RemoveNTW_NOTIFICATION_HS3_VIN_VDSVDS_4Handler(
        network_NTW_NOTIFICATION_HS3_VIN_VDSVDS_4HandlerRef_t handlerRef
    )override;
	static void onVDS_4(void* pData, void* pfOnEvt);

	virtual network_NTW_NOTIFICATION_HS3_VIN_VDSVDS_5HandlerRef_t network_AddNTW_NOTIFICATION_HS3_VIN_VDSVDS_5Handler(
        network_NTW_Signal_HandlerFunc_t HandlerPtr,
        void* contextPtr
    );
    virtual void network_RemoveNTW_NOTIFICATION_HS3_VIN_VDSVDS_5Handler(
        network_NTW_NOTIFICATION_HS3_VIN_VDSVDS_5HandlerRef_t handlerRef
    )override;
	static void onVDS_5(void* pData, void* pfOnEvt);

	virtual network_NTW_NOTIFICATION_HS3_VIN_VDSVDS_6HandlerRef_t network_AddNTW_NOTIFICATION_HS3_VIN_VDSVDS_6Handler(
        network_NTW_Signal_HandlerFunc_t HandlerPtr,
        void* contextPtr
    );
    virtual void network_RemoveNTW_NOTIFICATION_HS3_VIN_VDSVDS_6Handler(
        network_NTW_NOTIFICATION_HS3_VIN_VDSVDS_6HandlerRef_t handlerRef
    )override;
	static void onVDS_6(void* pData, void* pfOnEvt);


	virtual network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR2DHandlerRef_t network_AddNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR2DHandler(
        network_NTW_Signal_HandlerFunc_t HandlerPtr,
        void* contextPtr
    );
    virtual void network_RemoveNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR2DHandler(
        network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR2DHandlerRef_t handlerRef
    )override;
	static void onBouc_Ceint_AR2D(void* pData, void* pfOnEvt);


	virtual network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR2GHandlerRef_t network_AddNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR2GHandler(
        network_NTW_Signal_HandlerFunc_t HandlerPtr,
        void* contextPtr
    );
    virtual void network_RemoveNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR2GHandler(
        network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR2GHandlerRef_t handlerRef
    )override;

	static void onBouc_Ceint_AR2G(void* pData, void* pfOnEvt);


	virtual network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR2MILHandlerRef_t network_AddNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR2MILHandler(
        network_NTW_Signal_HandlerFunc_t HandlerPtr,
        void* contextPtr
    )override;
    
    virtual void network_RemoveNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR2MILHandler(
        network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR2MILHandlerRef_t handlerRef
    )override;
	static void onBouc_Ceint_AR2MIL(void* pData, void* pfOnEvt);


	virtual network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_CONDHandlerRef_t network_AddNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_CONDHandler(
        network_NTW_Signal_HandlerFunc_t HandlerPtr,
        void* contextPtr
    )override;
    virtual void network_RemoveNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_CONDHandler(
        network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_CONDHandlerRef_t handlerRef
    )override;
	static void onBouc_Ceint_COND(void* pData, void* pfOnEvt);


	virtual network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_PASSHandlerRef_t network_AddNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_PASSHandler(
        network_NTW_Signal_HandlerFunc_t HandlerPtr,
        void* contextPtr
    )override;
    virtual void network_RemoveNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_PASSHandler(
        network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_PASSHandlerRef_t handlerRef
    )override;
	static void onBouc_Ceint_PASS(void* pData, void* pfOnEvt);


	virtual network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR3DHandlerRef_t network_AddNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR3DHandler(
        network_NTW_Signal_HandlerFunc_t HandlerPtr,
        void* contextPtr
    )override;
    virtual void network_RemoveNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR3DHandler(
        network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR3DHandlerRef_t handlerRef
    )override;
	static void onBouc_Ceint_AR3D(void* pData, void* pfOnEvt);

	
	virtual network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR3GHandlerRef_t network_AddNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR3GHandler(
        network_NTW_Signal_HandlerFunc_t HandlerPtr,
        void* contextPtr
    )override;
    virtual void network_RemoveNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR3GHandler(
        network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AR3GHandlerRef_t handlerRef
    )override;
	static void onBouc_Ceint_AR3G(void* pData, void* pfOnEvt);

	virtual network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AVMILHandlerRef_t network_AddNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AVMILHandler(
        network_NTW_Signal_HandlerFunc_t HandlerPtr,
        void* contextPtr
    )override;
    virtual void network_RemoveNTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AVMILHandler(
        network_NTW_NOTIFICATION_HS3_CDE_BSRF_12BOUC_CEINT_AVMILHandlerRef_t handlerRef
    )override;
	static void onBouc_Ceint_AVMIL(void* pData, void* pfOnEvt);

    virtual network_NTW_NOTIFICATION_SC_INFO_BCM_442hKEY_POSHandlerRef_t network_AddNTW_NOTIFICATION_SC_INFO_BCM_442hKEY_POSHandler(
        network_NTW_Signal_HandlerFunc_t HandlerPtr,
        void* contextPtr
    );
    
    virtual void network_RemoveNTW_NOTIFICATION_SC_INFO_BCM_442hKEY_POSHandler(
        network_NTW_NOTIFICATION_SC_INFO_BCM_442hKEY_POSHandlerRef_t handlerRef
    );
    static void on442hKEY_POS(void* pData, void* pfOnEvt);

    virtual network_NTW_COMM_Synchronize_ChangeHandlerRef_t network_AddNTW_COMM_Synchronize_ChangeHandler(
        network_NTW_Synchronize_Change_HandlerFunc_t HandlerPtr,
        void* contextPtr
    )override;

    virtual void network_RemoveNTW_COMM_Synchronize_ChangeHandler(
        network_NTW_COMM_Synchronize_ChangeHandlerRef_t handlerRef
    )override;

    static void onSynchronize_ChangeHandler(void* pData, void* pfOnEvt);

    virtual network_NTW_COMM_SynchronizedHandlerRef_t network_AddNTW_COMM_SynchronizedHandler(
        network_NTW_Synchronized_HandlerFunc_t HandlerPtr,
        void* contextPtr
    )override;

    virtual void network_RemoveNTW_COMM_SynchronizedHandler(
        network_NTW_COMM_SynchronizedHandlerRef_t handlerRef
    )override;

    static void onSynchronizedHandler(void* pData, void* pfOnEvt);

    virtual void network_NTW_COMM_Receive_Signal_List(
        const network_NTW_RXSGN_Key_t* pSignalKeysPtr,
        size_t pSignalKeysSize,
        uint8_t* pSignalValuesPtr,
        size_t* pSignalValuesSizePtr
    ) override;    
    
    virtual void network_NTW_COMM_Receive_Signal(
        network_NTW_RXSGN_Key_t pSignalKey,
        uint8_t* pDataPtr,
        size_t* pDataSizePtr,
        network_NTW_COMM_Signal_Status_t* pStatusPtr
    ) override;

    virtual void network_NTW_COMM_Register_Signal(const network_NTW_RXSGN_Key_t* pSignalKeysPtr,size_t pSignalKeysSize) override;
    virtual void network_NTW_COMM_UnRegister_Signal(const network_NTW_RXSGN_Key_t* pSignalKeysPtr,size_t pSignalKeysSize) override;

    virtual void network_NTW_COMM_isSynchronized(
        uint8_t* pIsSynchronizedPtr
    ) override;

    static void setNWSync(bool sync);


protected:

private:
	C_CONTROLLER_IMP* m_ctrl;

};

