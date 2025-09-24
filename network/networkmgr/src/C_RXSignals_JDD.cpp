#include <sys/stat.h>
#include <sstream>
#include "C_RXSignals_JDD.h"

std::vector<C_RX_Signals_JDD::NTW_RX_Signals_JDD> C_RX_Signals_JDD::m_table_Jdd;

C_RX_Signals_JDD::C_RX_Signals_JDD(){}

C_RX_Signals_JDD::~C_RX_Signals_JDD()
{
	m_table_Jdd.clear();
}
void C_RX_Signals_JDD::Init_RX_Signals_JDD_Table()
{
	m_table_Jdd =
	{
        {"JOURNAL_ALERTES",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_CMF_0",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_CMF_1",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_CMF_2",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_OBC_0",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_OBC_1",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_OBC_2",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_VCU_0",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_VCU_1",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_VCU_2",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_MCU_0",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_MCU_1",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_MCU_2",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_UC_0",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_UC_1",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_UC_2",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_TBMU_0",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_TBMU_1",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_TBMU_2",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_ESM_0",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_ESM_1",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_ESM_2",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_AVAS_0",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_AVAS_1",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_AVAS_2",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_CMM_0",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_CMM_1",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_CMM_2",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_BV_0",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_BV_1",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_BV_2",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_DIRA_0",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_DIRA_1",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_DIRA_2",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_LVNSD_0",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_LVNSD_1",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_LVNSD_2",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_PLUS_0",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_PLUS_1",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_PLUS_2",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_PEPS_0",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_PEPS_1",0,std::vector<uint8_t>{},NTW_NOT_OK},
        {"JDD_PEPS_2",0,std::vector<uint8_t>{},NTW_NOT_OK}
    };
}
