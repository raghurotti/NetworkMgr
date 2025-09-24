/*
 * C_CONTROLLER_IMP.h
 *
 *  Created on: Dec 28, 2017
 *      Author: tbmnxvmuser
 */

#ifndef C_CONTROLLER_IMP_H_
#define C_CONTROLLER_IMP_H_

#include <atomic>
#include <condition_variable>
#include <mutex>
#include <thread>
#include "C_DLT_LOG.h"		
#include "C_COMMONAPI_CLIENT_IMP.h"
//#include "LC_CommonAPI_Client.h"
//#include "LC_Message.h"
//#include "LC_Queue.h"
#include "C_OBJ.h"
#include <cstring>
#include <stdexcept>

#include "C_COMMONAPI_SERVER_NetworkAPI_IMP.h"
#include "LegatoServer.h"
#include "C_COMMONAPI_CLIENT_IMP_JDD.h"
#include "C_COMMONAPI_SERVER_NetworkAPI_JDD.h"
//#include "C_LEGATO_PROXY_le_appCtrl.h"




template <typename T>
T extractFromPayload(const std::vector<uint8_t>& payload, size_t offset) {
    T value{};
    size_t availableBytes = (offset < payload.size()) ? payload.size() - offset : 0;
    size_t bytesToCopy = std::min(sizeof(T), availableBytes);

    if (bytesToCopy > 0) {
        std::memcpy(&value, &payload[offset], bytesToCopy);
    }

    return value;
}

template <typename T>
std::vector<uint8_t> convertToVector(const T& value) {
    std::vector<uint8_t> bytes(sizeof(T));

    // Copy the value's bytes into the vector
    std::memcpy(bytes.data(), &value, sizeof(T));

    return bytes;
}

//class C_COMMONAPI_SERVER_NetworkAPI_JDD;

class C_CONTROLLER_IMP : public C_OBJ{
public:
	C_CONTROLLER_IMP();
	virtual ~C_CONTROLLER_IMP();

	void init();

	//Getters

	C_COMMONAPI_SERVER_NetworkAPI_IMP & getCommonapiServer() {
		return m_commonapi_server;
	}

	C_COMMONAPI_CLIENT_IMP & getCommonapiClient() {
		return m_commonapi_client;
	}

	LegatoServer & getLegatoServer() {
		return m_legatoServer;
	}

C_COMMONAPI_SERVER_NetworkAPI_JDD & getCommonapiServer_jdd() {
		return m_commonapi_server_jdd;
	}

C_COMMONAPI_CLIENT_IMP_JDD & getCommonapiClient_JDD() {
		return m_commonapi_client_jdd;
	}

private:
	inline C_DLT_LOG& dlt_logger(DltLogLevelType p_loglevel);
    static C_DLT_LOG m_dlt_log;
	

	//void fireNotificationEvent(const lc_int_message_t& pMessage);

	//std::thread m_thread;
	std::atomic_bool m_is_running;
	//lifecycle::queue<lc_message_t> m_queue;

    C_COMMONAPI_SERVER_NetworkAPI_IMP m_commonapi_server;
	C_COMMONAPI_CLIENT_IMP m_commonapi_client;
	LegatoServer m_legatoServer;
	C_COMMONAPI_SERVER_NetworkAPI_JDD m_commonapi_server_jdd;
	C_COMMONAPI_CLIENT_IMP_JDD m_commonapi_client_jdd;
	//LegatoProxy_appCtrl m_legatoProxy_le_appCtrl;
};

// === Inline Definition

inline C_DLT_LOG& C_CONTROLLER_IMP::dlt_logger(DltLogLevelType p_loglevel)
{
	return m_dlt_log.Log(p_loglevel, this);
}



#endif /* C_CONTROLLER_IMP_H_ */
