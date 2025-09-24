#ifndef C_RXSIGNALS_JDD_H
#define C_RXSIGNALS_JDD_H

//#pragma once
#include <mutex>
#include <vector>
#include "C_RXSignals_JDD.h"



class C_RX_Signals_JDD
{
 public:
    C_RX_Signals_JDD();
    virtual ~C_RX_Signals_JDD();

    typedef struct
	{
        std::string signal_name = "";
		uint8_t enabled = 0;
		std::vector<uint8_t> data;
		uint8_t valid = 0;
		

	} NTW_RX_Signals_JDD;
    void Init_RX_Signals_JDD_Table();
    static std::vector<NTW_RX_Signals_JDD> m_table_Jdd;

    typedef enum
	{
		NTW_OK = 0,
		NTW_NOT_OK
	} NTW_Status;

};


#endif

