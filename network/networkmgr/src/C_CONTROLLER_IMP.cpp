/*
 * C_CONTROLLER_IMP.cpp
 *
 *  Created on: Dec 28, 2017
 *      Author: tbmnxvmuser
 */

#include "C_CONTROLLER_IMP.h"
//#include "C_TRACE.h"
//#include "C_Modem.h"

#include <chrono>
#include <thread>

using namespace std;

#define CHECK_BIT(var,pos) ((bool)((var) & (1<<(pos))))

C_DLT_LOG C_CONTROLLER_IMP::m_dlt_log;

C_CONTROLLER_IMP::C_CONTROLLER_IMP() : C_OBJ(), m_is_running(false),
 m_commonapi_server(this), m_legatoServer(this), m_commonapi_client(this),
 m_commonapi_server_jdd(this),m_commonapi_client_jdd(this)
 {}

C_CONTROLLER_IMP::~C_CONTROLLER_IMP()
{
    m_commonapi_client.EndInterface();
    m_commonapi_server.EndInterface();

    m_commonapi_server_jdd.EndInterface();
    m_commonapi_client_jdd.EndInterface();
    // Ask the thread to stop and wait for it
    m_is_running.store(false);
    //m_thread.join();

}

void C_CONTROLLER_IMP::init()
{
    C_OBJ::Init();
    // DLT init, which is context_register, must be done here in Application::init because DLT
    // application_register is done in App_Base::open which is calling  App_Base::init which is
    // overload by application class.
    m_dlt_log.init("CTRL", "NRE Skeleton client controller");

	dlt_logger(DLT_LOG_INFO) << " __NetworkManager legato v1.0 __ " << C_DLT_LOG::endl;

    dlt_logger(DLT_LOG_INFO) << "LegatoServer | Initializing legato server interfaces" << C_DLT_LOG::endl;
    m_legatoServer.Init();
    dlt_logger(DLT_LOG_INFO) << "LegatoServer | Initializing...done" << C_DLT_LOG::endl;


	

    m_is_running.store(true);
    std::thread { &C_COMMONAPI_SERVER_NetworkAPI_IMP::init, &m_commonapi_server}.detach();
    std::thread { &C_COMMONAPI_CLIENT_IMP::Init, &m_commonapi_client, &m_commonapi_server}.detach(); //someip rcv thread
    std::thread { &C_COMMONAPI_SERVER_NetworkAPI_JDD::init,  &m_commonapi_server_jdd}.detach();
    std::thread { &C_COMMONAPI_CLIENT_IMP_JDD::Init, &m_commonapi_client_jdd, &m_commonapi_server_jdd}.detach(); 

    dlt_logger(DLT_LOG_INFO) << __PRETTY_FUNCTION__ << " Init Network CONTROLLER Ok" << C_DLT_LOG::endl;
}



