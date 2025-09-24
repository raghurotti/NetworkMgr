#include "C_COMMONAPI_CLIENT_IMP.h"
#include <C_CONTROLLER_IMP.h>
#include <cstring>
#include <chrono>
#include <thread>
#include <mutex>

constexpr size_t DATA_NO_OFFSET = 0; // Offset for dataNo
constexpr size_t PAYLOAD_OFFSET = 4; // Offset where payload begins
constexpr size_t HEADER_DATA_OFFSET = 4;
constexpr size_t SLI_OFFSET = 1;
#define SOC_Ready_Status 2U

using namespace nre;

C_COMMONAPI_CLIENT_IMP::C_COMMONAPI_CLIENT_IMP(
	C_CONTROLLER_IMP *p_ctrl) : m_ctrl(p_ctrl)
{
	m_sendCANDataThread = std::thread(&C_COMMONAPI_CLIENT_IMP::sendCANData, this);
}

C_COMMONAPI_CLIENT_IMP::~C_COMMONAPI_CLIENT_IMP()
{
	{
		std::lock_guard<std::mutex> lock(queueMutex);
		m_terminateWorker = true;
	}
	m_queueCondition.notify_one();
	if (m_sendCANDataThread.joinable())
	{
		m_sendCANDataThread.join();
	}
}

void C_COMMONAPI_CLIENT_IMP::Init(C_COMMONAPI_SERVER_NetworkAPI_IMP *p_commonApiServer)
{
	ClassLog(DLT_LOG_VERBOSE) << "C_COMMONAPI_CLIENT_IMP Init" << C_DLT_LOG::endl;
	commonApiServer = p_commonApiServer;
	InitInterface();
	initC_RX_Signals();
}

void C_COMMONAPI_CLIENT_IMP::SubscribeLifecycle()
{
	ClassLog(DLT_LOG_INFO) << "subscription to lifecycle notifications" << C_DLT_LOG::endl;
	(void)getLifecycleAPIProxy()->getLC_NOTIFICATION_State_plusEvent().subscribe(
		[this](const Lifecycle::Interface::LifecycleTypes::LC_State &state,
			   const Lifecycle::Interface::LifecycleTypes::LC_WakeupSource &wakeUp,
			   const Lifecycle::Interface::LifecycleTypes::LC_CanStatus &canStatus,
			   const Lifecycle::Interface::LifecycleTypes::LC_MainBatteryStatus &mainBatteryStatus,
			   const Lifecycle::Interface::LifecycleTypes::LC_VTMstate &vtmState)
		{
			this->LC_StateEvent_Notification(state, wakeUp, canStatus, mainBatteryStatus, vtmState);
		});
}

void C_COMMONAPI_CLIENT_IMP::LC_StateEvent_Notification(
	const Lifecycle::Interface::LifecycleTypes::LC_State &pState,
	const Lifecycle::Interface::LifecycleTypes::LC_WakeupSource &pWakeUp,
	const Lifecycle::Interface::LifecycleTypes::LC_CanStatus &pCanStatus,
	const Lifecycle::Interface::LifecycleTypes::LC_MainBatteryStatus &pMainBatteryStatus,
	const Lifecycle::Interface::LifecycleTypes::LC_VTMstate &pVtmState)
{
	ClassLog(DLT_LOG_INFO) << "Received new lifecycle state: '" << pState << C_DLT_LOG::endl;
}

void C_COMMONAPI_CLIENT_IMP::SOC_Channel_CAN_ProxyAvailable()
{
	getSOC_Channel_CANProxy()->getGetRawEvent().subscribe(
		[this](const CommonAPI::ByteBuffer &bytebuffer)
		{ this->onCANdataReceived(bytebuffer); });
	ClassLog(DLT_LOG_INFO) << "SOC_Channel_CAN_ProxyAvailable" << C_DLT_LOG::endl;
}

void C_COMMONAPI_CLIENT_IMP::SOC_Channel_CALIB_ProxyAvailable()
{
	ClassLog(DLT_LOG_INFO) << "SOC_Channel_CALIB_ProxyAvailable :"  << C_DLT_LOG::endl;
}

void C_COMMONAPI_CLIENT_IMP::SOC_NTW_API_ProxyAvailable()
{
	getSOC_NTW_APIProxy()->getNTW_ComSyncAttribute().getChangedEvent().subscribe(
		[this](const uint8_t &ntwSync)
		{ this->onNTW_SyncChanged(ntwSync); });
	ClassLog(DLT_LOG_INFO) << "SOC_NTW_API_ProxyAvailable" << C_DLT_LOG::endl;
}

void C_COMMONAPI_CLIENT_IMP::LifecycleAPI_ProxyAvailable()
{
	SubscribeLifecycle();
	ClassLog(DLT_LOG_INFO) << "LifecycleAPI_ProxyAvailable" << C_DLT_LOG::endl;
}

bool C_COMMONAPI_CLIENT_IMP::getNWSyncState()
{
	return m_pIsSynchronized;
}

void C_COMMONAPI_CLIENT_IMP::onNTW_SyncChanged(uint8_t ntwSync)
{
	ClassLog(DLT_LOG_INFO) << "onNTW_SyncChanged networkSync: '" << ntwSync << C_DLT_LOG::endl;
	CommonAPI::CallStatus  _internalCallStatus;
	if (ntwSync == C_RX_Signals::NTW_Status::NTW_NOT_OK)
	{
		std::lock_guard<std::mutex> guard(m_tableMutex);
		C_RX_Signals::m_table.clear();
		initC_RX_Signals();
		m_ctrl->getCommonapiClient_JDD().handleJDDNWSync();

		m_pIsSynchronized = false;
	}
	else
	{
		m_pIsSynchronized = true;
		m_ctrl->getCommonapiServer().fireNTW_COMM_SynchronizedEvent();
		m_ctrl->getLegatoServer().broadcast_SynchronizedHandler_Event();
		getSOC_LIFECYCLEProxy()->SendEvent_SOC_Ready(SOC_Ready_Status, _internalCallStatus);
		if (_internalCallStatus == CommonAPI::CallStatus::SUCCESS)
		{
			ClassLog(DLT_LOG_INFO) << "Sync MCU trigerred" << C_DLT_LOG::endl;
		}
		else
		{
			ClassLog(DLT_LOG_INFO) << "Failed to send Sync MCU" << C_DLT_LOG::endl;
		}
	}
	m_ctrl->getLegatoServer().setNWSync(m_pIsSynchronized);
	m_ctrl->getLegatoServer().broadcast_Synchronize_ChangeHandler_Event(m_pIsSynchronized);
}

void C_COMMONAPI_CLIENT_IMP::sendSignal(C_COMMONAPI_CLIENT_IMP::iviCanDatasend pSignalKey, std::vector<uint8_t> pData, uint32_t pDataSize)
{
	ClassLog(DLT_LOG_VERBOSE) << "sendSignal " << C_DLT_LOG::endl;

	if (getSOC_Channel_CANProxy() == nullptr)
	{
		ClassLog(DLT_LOG_VERBOSE) << "CAN channel proxy not available." << C_DLT_LOG::endl;
		return;
	}
	else
	{
		size_t bufferSize = HEADER_DATA_OFFSET + pData.size(); // Total buffer size
		ClassLog(DLT_LOG_VERBOSE) << "sendSignal : Total buffer size" << bufferSize <<C_DLT_LOG::endl;
		uint8_t *data_arr = new uint8_t[bufferSize]();		   // Dynamically allocate and initialize buffer

		size_t k = 0;

		// Signal Key (Index 0 and 1)
		uint16_t signalKey = static_cast<uint16_t>(pSignalKey);
		data_arr[k++] = (signalKey >> 8) & 0xFF; // MSB of Signal Key
		data_arr[k++] = signalKey & 0xFF;		 // LSB of Signal Key

		// Reserved Fields (Index 2 and 3)
		data_arr[k++] = 0U; // Reserved
		data_arr[k++] = 0U; // Reserved

		// Copy Signal Data
		for (size_t i = 0; i < pData.size(); ++i)
		{
			data_arr[k++] = pData[i];
		}

		// Wrap the payload in a ByteBuffer
		CommonAPI::ByteBuffer bufferCAN(bufferSize);
		std::memcpy(bufferCAN.data(), data_arr, bufferSize);

		delete[] data_arr; // Free dynamically allocated memory

		// Send the signal using SendRaw
		CommonAPI::CallStatus callStatus;
		uint32_t _result;
		getSOC_Channel_CANProxy()->SendRaw(bufferCAN, callStatus, _result, nullptr);

		// Log the status of the send operation
		if (callStatus == CommonAPI::CallStatus::SUCCESS)
		{
			auto data = extractFromPayload<uint32_t>(pData, 0);
			ClassLog(DLT_LOG_INFO) << "sendSignal() key =" << signalKey 
			<< "Signal Name =" << C_RX_Signals::m_table[signalKey].signal_name
			<< "Data sent to MCU =" << data <<C_DLT_LOG::endl;
		}
		else
		{
			ClassLog(DLT_LOG_INFO) << "Failed to send signal with key " << signalKey;
		}
	}
}

void C_COMMONAPI_CLIENT_IMP::sendcandata(const std::vector<NetworkManager::NetworkTypes::t_s_NTW_Signal> &_pSignals, bool isSLIdata)
{
	ClassLog(DLT_LOG_VERBOSE) << "sendcandata" << C_DLT_LOG::endl;
	if (getSOC_Channel_CANProxy() == nullptr)
	{
		ClassLog(DLT_LOG_VERBOSE) << "CAN channel proxy not available." << C_DLT_LOG::endl;
	}
	else
	{
		for (const auto &signal : _pSignals)
		{
			// Calculate buffer size dynamically
			size_t bufferSize;

			if(isSLIdata)
			{
				bufferSize = HEADER_DATA_OFFSET + SLI_OFFSET + signal.getData().size();
			}
			else
			{
				bufferSize = HEADER_DATA_OFFSET + signal.getData().size();
			}

			uint8_t *bufferArray = new uint8_t[bufferSize]();
			size_t k = 0;
			// Signal Key (Index 0 and 1)
			uint16_t signalKey = static_cast<uint16_t>(signal.getPSignalKey());
			
			if(isSLIdata)
			{
				bufferArray[k++] = 0xA5;	//CALIB request from MCU as calib channel will be used
				std::this_thread::sleep_for(std::chrono::milliseconds(100));
			}			
			bufferArray[k++] = (signalKey >> 8) & 0xFF; // MSB of Signal Key
			bufferArray[k++] = signalKey & 0xFF;		// LSB of Signal Key

			// Reserved Fields (Index 2 and 3)
			bufferArray[k++] = 0U; // Reserved
			bufferArray[k++] = 0U; // Reserved

			// Copy signal data
			const auto &data = signal.getData();
			std::copy(data.begin(), data.end(), bufferArray + k);

			// Wrap the payload in a ByteBuffer
			CommonAPI::ByteBuffer bufferCAN(bufferSize);
			std::memcpy(bufferCAN.data(), bufferArray, bufferSize);
			delete[] bufferArray;

			// Queue the request
			{
				std::lock_guard<std::mutex> lock(queueMutex);
				m_requestQueue.push({signalKey, bufferCAN, isSLIdata});
			}

			auto data_val = extractFromPayload<uint32_t>(signal.getData(), 0);
			ClassLog(DLT_LOG_VERBOSE) << "sendSignal :Data queued/to be sent to MCU " << data_val <<C_DLT_LOG::endl;
			// Notify the worker thread
			m_queueCondition.notify_one();
		}
	}
}

void C_COMMONAPI_CLIENT_IMP::initC_RX_Signals()
{
	mC_RX_Signals.Init_RX_Signals_Table();
}

// Other parts of your code like the setup of the signal in vector continue as before.

bool C_COMMONAPI_CLIENT_IMP::sendCANData()
{
	while (!m_terminateWorker || !m_requestQueue.empty())
	{
		CANRequest request;
		// Wait for a request or termination signal
		{
			std::unique_lock<std::mutex> lock(queueMutex);
			m_queueCondition.wait(lock, [this]()
								  { return !m_requestQueue.empty() || m_terminateWorker.load(); });

			if (m_terminateWorker && m_requestQueue.empty())
			{
				return true; // Graceful termination
			}
			// Get the next request
			request = std::move(m_requestQueue.front());
			m_requestQueue.pop();
		}

		// Process the request
		CommonAPI::CallStatus callStatus;
		uint32_t _result;
		try
		{
			if(request.isSLISignal)			   
			{
				getSOC_Channel_CALIBProxy()->SendRaw(request.buffer, callStatus, _result, nullptr);
			}
			else
			{
				getSOC_Channel_CANProxy()->SendRaw(request.buffer, callStatus, _result, nullptr);
			}		

			if (callStatus == CommonAPI::CallStatus::SUCCESS)
			{
				for(unsigned var = 0; var < request.buffer.size(); var++)
				{
					ClassLog(DLT_LOG_INFO) << "Buffer to MCU " << request.buffer[var] << " sent successfully." << C_DLT_LOG::endl;					
				}				
			}
			else
			{
				ClassLog(DLT_LOG_INFO) << "Failed to send signal with key " << request.signalKey << C_DLT_LOG::endl;
			}
		}
		catch (const std::exception &ex)
		{
			ClassLog(DLT_LOG_VERBOSE) << "Exception during SendRaw: " << C_DLT_LOG::endl;
			return false; // Return failure if an exception occurs
		}
	}

	return true; // Graceful termination
}

void C_COMMONAPI_CLIENT_IMP::onCANdataReceived(const CommonAPI::ByteBuffer &b_ByteBuffer)
{
	uint32_t size = 1024;
	uint8_t l_rx_buf[size];
	std::memcpy(l_rx_buf, b_ByteBuffer.data(), b_ByteBuffer.size());
	uint32_t dataNo = static_cast<uint32_t>((l_rx_buf[DATA_NO_OFFSET] << 8) | (l_rx_buf[DATA_NO_OFFSET + 1]));
	std::vector<uint8_t> payload;
	//ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo " << dataNo << C_DLT_LOG::endl;
	size_t buffSize = 0;
	std::lock_guard<std::mutex> guard(m_tableMutex);

	if (dataNo < C_RX_Signals::m_table.size())
	{
		buffSize = C_RX_Signals::m_table[dataNo].sizeOf;
		C_RX_Signals::m_table[dataNo].data.clear();
	}
	else
	{
		ClassLog(DLT_LOG_INFO) << "onCANdataReceived :Invalid dataNo " << dataNo << C_DLT_LOG::endl;
		return;
	}

	for (unsigned i = 0; i < buffSize; i++)
	{
		C_RX_Signals::m_table[dataNo].data.push_back(l_rx_buf[i + PAYLOAD_OFFSET]);
		payload.push_back(l_rx_buf[i + PAYLOAD_OFFSET]);
		C_RX_Signals::m_table[dataNo].valid = C_RX_Signals::NTW_Status::NTW_OK;
		//ClassLog(DLT_LOG_INFO) << "onCANdataReceived :Data items " << l_rx_buf[i + PAYLOAD_OFFSET] << C_DLT_LOG::endl;
	}
	//ClassLog(DLT_LOG_VERBOSE) << "onCANdataReceived :Data input Type " << C_RX_Signals::m_table[dataNo].signal_typeid << " :Data output Type " << C_RX_Signals::m_table[dataNo].output_typeid << C_DLT_LOG::endl;
	C_RX_Signals::m_table[dataNo].data.clear();

	if (C_RX_Signals::m_table[dataNo].signal_typeid == "uint8_t")
	{
		auto data = extractFromPayload<uint8_t>(payload, 0);
		payload.clear();
		//ClassLog(DLT_LOG_INFO) << "Inside Input type uint8_t onCANdataReceived :Received Data " << data << C_DLT_LOG::endl;
		if (C_RX_Signals::m_table[dataNo].output_typeid == "uint8_t")
		{
			uint8_t tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
		else if (C_RX_Signals::m_table[dataNo].output_typeid == "uint16_t")
		{
			uint16_t tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
		else if (C_RX_Signals::m_table[dataNo].output_typeid == "uint32_t")
		{
			uint32_t tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
		else if (C_RX_Signals::m_table[dataNo].output_typeid == "uint64_t")
		{
			uint64_t tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
		else if (C_RX_Signals::m_table[dataNo].output_typeid == "int8_t")
		{
			int8_t tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
		else if (C_RX_Signals::m_table[dataNo].output_typeid == "int16_t")
		{
			int16_t tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
		else if (C_RX_Signals::m_table[dataNo].output_typeid == "float")
		{
			float tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
	}
	else if (C_RX_Signals::m_table[dataNo].signal_typeid == "uint16_t")
	{
		auto data = extractFromPayload<uint16_t>(payload, 0);
		payload.clear();
		//ClassLog(DLT_LOG_INFO) << "Inside Input type uint16_t onCANdataReceived :Received Data " << data << C_DLT_LOG::endl;
		if (C_RX_Signals::m_table[dataNo].output_typeid == "uint8_t")
		{
			uint8_t tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
		else if (C_RX_Signals::m_table[dataNo].output_typeid == "uint16_t")
		{
			uint16_t tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
		else if (C_RX_Signals::m_table[dataNo].output_typeid == "uint32_t")
		{
			uint32_t tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
		else if (C_RX_Signals::m_table[dataNo].output_typeid == "uint64_t")
		{
			uint64_t tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
		else if (C_RX_Signals::m_table[dataNo].output_typeid == "int8_t")
		{
			int8_t tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
		else if (C_RX_Signals::m_table[dataNo].output_typeid == "int16_t")
		{
			int16_t tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
		else if (C_RX_Signals::m_table[dataNo].output_typeid == "float")
		{
			float tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
	}
	else if (C_RX_Signals::m_table[dataNo].signal_typeid == "uint32_t")
	{
		auto data = extractFromPayload<uint32_t>(payload, 0);
		payload.clear();
		//ClassLog(DLT_LOG_INFO) << "Inside Input type uint32_t onCANdataReceived :Received Data " << data << C_DLT_LOG::endl;
		if (C_RX_Signals::m_table[dataNo].output_typeid == "uint8_t")
		{
			uint8_t tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
		else if (C_RX_Signals::m_table[dataNo].output_typeid == "uint16_t")
		{
			uint16_t tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
		else if (C_RX_Signals::m_table[dataNo].output_typeid == "uint32_t")
		{
			uint32_t tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
		else if (C_RX_Signals::m_table[dataNo].output_typeid == "uint64_t")
		{
			uint64_t tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
		else if (C_RX_Signals::m_table[dataNo].output_typeid == "int8_t")
		{
			int8_t tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
		else if (C_RX_Signals::m_table[dataNo].output_typeid == "int16_t")
		{
			int16_t tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
		else if (C_RX_Signals::m_table[dataNo].output_typeid == "float")
		{
			float tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
	}
	else if (C_RX_Signals::m_table[dataNo].signal_typeid == "uint64_t")
	{
		auto data = extractFromPayload<uint64_t>(payload, 0);
		payload.clear();
		//ClassLog(DLT_LOG_INFO) << "Inside Input type uint64_t onCANdataReceived :Received Data " << data << C_DLT_LOG::endl;
		if (C_RX_Signals::m_table[dataNo].output_typeid == "uint8_t")
		{
			uint8_t tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
		else if (C_RX_Signals::m_table[dataNo].output_typeid == "uint16_t")
		{
			uint16_t tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
		else if (C_RX_Signals::m_table[dataNo].output_typeid == "uint32_t")
		{
			uint32_t tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
		else if (C_RX_Signals::m_table[dataNo].output_typeid == "uint64_t")
		{
			uint64_t tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
		else if (C_RX_Signals::m_table[dataNo].output_typeid == "int8_t")
		{
			int8_t tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
		else if (C_RX_Signals::m_table[dataNo].output_typeid == "int16_t")
		{
			int16_t tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
		else if (C_RX_Signals::m_table[dataNo].output_typeid == "float")
		{
			float tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
	}
	else if (C_RX_Signals::m_table[dataNo].signal_typeid == "int8_t")
	{
		auto data = extractFromPayload<int8_t>(payload, 0);
		payload.clear();
		//ClassLog(DLT_LOG_INFO) << "Inside Input type int8_t onCANdataReceived :Received Data " << data << C_DLT_LOG::endl;
		if (C_RX_Signals::m_table[dataNo].output_typeid == "uint8_t")
		{
			uint8_t tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
		else if (C_RX_Signals::m_table[dataNo].output_typeid == "uint16_t")
		{
			uint16_t tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
		else if (C_RX_Signals::m_table[dataNo].output_typeid == "uint32_t")
		{
			uint32_t tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
		else if (C_RX_Signals::m_table[dataNo].output_typeid == "uint64_t")
		{
			uint64_t tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
		else if (C_RX_Signals::m_table[dataNo].output_typeid == "int8_t")
		{
			int8_t tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
		else if (C_RX_Signals::m_table[dataNo].output_typeid == "int16_t")
		{
			int16_t tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
		else if (C_RX_Signals::m_table[dataNo].output_typeid == "float")
		{
			float tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
	}
	else if (C_RX_Signals::m_table[dataNo].signal_typeid == "int16_t")
	{
		auto data = extractFromPayload<int16_t>(payload, 0);
		payload.clear();
		//ClassLog(DLT_LOG_INFO) << "Inside Input type int16_t onCANdataReceived :Received Data " << data << C_DLT_LOG::endl;
		if (C_RX_Signals::m_table[dataNo].output_typeid == "uint8_t")
		{
			uint8_t tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
		else if (C_RX_Signals::m_table[dataNo].output_typeid == "uint16_t")
		{
			uint16_t tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
		else if (C_RX_Signals::m_table[dataNo].output_typeid == "uint32_t")
		{
			uint32_t tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
		else if (C_RX_Signals::m_table[dataNo].output_typeid == "uint64_t")
		{
			uint64_t tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
		else if (C_RX_Signals::m_table[dataNo].output_typeid == "int8_t")
		{
			int8_t tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
		else if (C_RX_Signals::m_table[dataNo].output_typeid == "int16_t")
		{
			int16_t tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
		else if (C_RX_Signals::m_table[dataNo].output_typeid == "float")
		{
			float tempData = (data * C_RX_Signals::m_table[dataNo].scale) + C_RX_Signals::m_table[dataNo].offset;
			payload = convertToVector(tempData);
			ClassLog(DLT_LOG_INFO) << "onCANdataReceived :dataNo = " 
				<< dataNo << "Signal Name =" << C_RX_Signals::m_table[dataNo].signal_name
				<< "Raw value =" << data 
				<< "Physical value ="<< tempData << C_DLT_LOG::endl;
		}
	}
	C_RX_Signals::m_table[dataNo].data = payload;
	commonApiServer->notifyDataReceived(dataNo, payload);
}
 
C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal C_COMMONAPI_CLIENT_IMP::RX_Signal_Mapping(NetworkManager::NetworkTypes::NTW_RXSGN_Key RX_key)
{
	std::map<NetworkManager::NetworkTypes::NTW_RXSGN_Key, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal> MCU_to_TCU_RX_SIGNAL_MAP =
		{
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_HDC_3_SIG_STEERWHL_PUSH_1, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_ETAT_HDC_3_STEERWHL_PUSH_1},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_HDC_3_SIG_STEERWHL_PUSH_2, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_ETAT_HDC_3_STEERWHL_PUSH_2},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_HDC_3_SIG_STEERWHL_PUSH_3, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_ETAT_HDC_3_STEERWHL_PUSH_3},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_HDC_3_SIG_STEERWHL_PUSH_4, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_ETAT_HDC_3_STEERWHL_PUSH_4},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_HDC_3_SIG_STEERWHL_PUSH_5, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_ETAT_HDC_3_STEERWHL_PUSH_5},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_HDC_3_SIG_STEERWHL_PUSH_6, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_ETAT_HDC_3_STEERWHL_PUSH_6},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_HDC_3_SIG_STEERWHL_PUSH_7, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_ETAT_HDC_3_STEERWHL_PUSH_7},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_HDC_3_SIG_STEERWHL_PUSH_8, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_ETAT_HDC_3_STEERWHL_PUSH_8},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_HDC_3_SIG_DMDP_XVV_SET_PLUS, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DMDP_XVV_SET_PLUS},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_HDC_3_SIG_DMDP_XVV_SET_MOINS, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DMDP_XVV_SET_MOINS},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_HDC_3_SIG_DMDP_XVV_ACTIVE_DESACTIVE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DMDP_XVV_ACTIVE_DESACTIVE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_HDC_3_SIG_DMD_GAP_VCI, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DMD_GAP_VCI},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_HDC_3_SIG_DMD_OK_VCI, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DMD_OK_VCI},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_INFO_CRASH_SIG_ET_INHIBITION, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ET_INHIBITION},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_INFO_CRASH_SIG_FRONT_REPAR, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_FRONT_REPAR},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_INFO_CRASH_SIG_FRONT_F_VIT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_FRONT_F_VIT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_INFO_CRASH_SIG_FRONT_M_VIT_1, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_FRONT_M_VIT_1},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_INFO_CRASH_SIG_FRONT_M_VIT_2, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_FRONT_M_VIT_2},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_INFO_CRASH_SIG_FRONT_G_VIT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_FRONT_G_VIT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_INFO_CRASH_SIG_LAT_REPAR, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_LAT_REPAR},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_INFO_CRASH_SIG_LAT_F_VIT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_LAT_F_VIT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_INFO_CRASH_SIG_LAT_M_VIT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_LAT_M_VIT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_INFO_CRASH_SIG_LAT_G_VIT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_LAT_G_VIT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_INFO_CRASH_SIG_ARR_REPAR, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ARR_REPAR},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_INFO_CRASH_SIG_ARR_F_VIT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ARR_F_VIT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_INFO_CRASH_SIG_ARR_M_VIT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ARR_M_VIT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_INFO_CRASH_SIG_ARR_G_VIT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ARR_G_VIT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_INFO_CRASH_SIG_RETOURN, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_RETOURN},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_INFO_CRASH_SIG_INFO_CRASH, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_INFO_CRASH},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_INFO_CRASH_SIG_SIDE_OF_LATERAL_CRASH, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_SIDE_OF_LATERAL_CRASH},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_INFO_CRASH_SIG_ECALL_CRASH, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ECALL_CRASH},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_INFO_CRASH_SIG_PIETON, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_PIETON},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_2_SIG_VITESSE_LACET_BRUTE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_VITESSE_LACET_BRUTE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_2_SIG_ACCEL_LAT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ACCEL_LAT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_11_SIG_MODE_CHARGE_IN_PROGRESS, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MODE_CHARGE_IN_PROGRESS},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_11_SIG_OBC_PLUG_STATE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_NUMBER},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_11_SIG_DIST_VHL_L_LINE_EXT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DIST_VHL_L_LINE_EXT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_11_SIG_DIST_VHL_R_LINE_EXT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DIST_VHL_R_LINE_EXT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_11_SIG_SEC_DIST_VHL_L_LINE_EXT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_SEC_DIST_VHL_L_LINE_EXT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_11_SIG_SEC_DIST_VHL_R_LINE_EXT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_SEC_DIST_VHL_R_LINE_EXT},
			/*{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_COMMANDES_BSI_36_SIG_SENS_ROULAGE,C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_COMMANDES_BSI_36__SENS_ROULAGE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_COMMANDES_BSI_36_SIG_ETAT_JOUR_NUIT,C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ETAT_JOUR_NUIT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_COMMANDES_BSI_36_SIG_MODE_ECO,C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MODE_ECO},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_COMMANDES_BSI_36_SIG_ETAT_JN,C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_COMMANDES_BSI_36_ETAT_JN},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_COMMANDES_BSI_36_SIG_DEM_EFFAC_DEF,C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DEM_EFFAC_DEF},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_COMMANDES_BSI_36_SIG_PHASE_VIE,C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_PHASE_VIE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_COMMANDES_BSI_36_SIG_VALID_CAFR,C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_VALID_CAFR},*/
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_INFOS_HYBRIDE_7_SIG_DIST_TRAJINST_TOT_ZEVPCT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DIST_TRAJINST_TOT_ZEVPCT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_RMS4_VCU_SIG_HV_BATT_NB_PROBE_TEMP_MAX, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HV_BATT_NB_PROBE_TEMP_MAX},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_RMS4_VCU_SIG_HV_BATT_NB_PROBE_TEMP_MIN, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HV_BATT_NB_PROBE_TEMP_MIN},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_RMS4_VCU_SIG_HV_BATT_TEMP_MIN, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HV_BATT_TEMP_MIN},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_RMS4_VCU_SIG_HV_BATT_ALERT_LOW_SOC, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HV_BATT_ALERT_LOW_SOC},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_RMS4_VCU_SIG_HV_BATT_PROB_TEMP_NUMBER, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HV_BATT_PROB_TEMP_NUMBER},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_RMS4_VCU_SIG_HV_BATT_PROB_VOLT_NUMBER, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HV_BATT_PROB_VOLT_NUMBER},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_UCF_SIG_FAULT_PULS_CNT_FL, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_FAULT_PULS_CNT_FL},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_UCF_SIG_PULS_CNT_WHEEL_FL, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_PULS_CNT_WHEEL_FL},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_UCF_SIG_FAULT_PULS_CNT_FR, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_FAULT_PULS_CNT_FR},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_UCF_SIG_PULS_CNT_WHEEL_FR, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_PULS_CNT_WHEEL_FR},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_UCF_SIG_FAULT_PULS_CNT_RL, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_FAULT_PULS_CNT_RL},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_UCF_SIG_PULS_CNT_WHEEL_RL, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_PULS_CNT_WHEEL_RL},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_UCF_SIG_FAULT_PULS_CNT_RR, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_FAULT_PULS_CNT_RR},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_UCF_SIG_PULS_CNT_WHEEL_RR, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_PULS_CNT_WHEEL_RR},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_CDE_PACK_DYN_2_SIG_CONSO_INST_PCT_PWT_ELEC, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_CONSO_INST_PCT_PWT_ELEC},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_CDE_PACK_DYN_2_SIG_CONSO_INST_PCT_CFT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_CONSO_INST_PCT_CFT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_LID_BATTCELLVOLT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_NUMBER},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT97_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT97_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT93_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT93_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT9_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT9_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT89_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT89_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT85_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT85_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT81_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT81_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT77_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT77_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT73_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT73_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT69_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT69_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT65_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT65_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT61_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT61_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT57_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT57_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT53_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT53_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT5_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT5_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT49_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT49_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT45_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT45_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT41_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT41_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT37_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT37_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT33_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT33_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT29_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT29_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT25_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT25_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT21_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT21_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT17_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT17_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT13_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT13_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT105_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT105_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT101_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT101_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT1_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT1_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT98_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT98_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT94_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT94_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT90_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT90_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT86_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT86_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT82_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT82_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT78_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT78_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT74_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT74_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT70_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT70_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT66_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT66_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT62_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT62_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT6_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT6_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT58_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT58_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT54_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT54_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT50_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT50_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT46_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT46_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT42_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT42_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT38_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT38_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT34_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT34_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT30_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT30_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT26_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT26_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT22_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT22_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT2_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT2_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT18_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT18_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT14_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT14_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT106_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT106_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT102_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT102_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT10_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT10_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT99_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT99_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT95_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT95_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT91_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT91_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT87_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT87_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT83_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT83_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT79_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT79_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT75_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT75_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT71_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT71_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT7_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT7_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT67_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT67_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT63_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT63_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT59_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT59_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT55_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT55_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT51_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT51_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT47_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT47_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT43_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT43_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT39_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT39_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT35_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT35_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT31_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT31_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT3_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT3_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT27_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT27_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT23_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT23_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT19_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT19_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT15_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT15_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT11_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT11_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT107_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT107_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT103_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT103_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT96_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT96_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT92_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT92_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT88_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT88_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT84_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT84_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT80_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT80_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT8_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT8_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT76_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT76_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT72_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT72_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT68_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT68_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT64_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT64_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT60_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT60_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT56_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT56_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT52_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT52_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT48_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT48_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT44_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT44_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT40_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT40_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT4_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT4_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT36_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT36_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT32_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT32_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT28_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT28_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT24_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT24_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT20_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT20_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT16_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT16_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT12_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT12_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT108_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT108_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT104_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT104_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU334_SIG_BMS_BATTCELLVOLT100_14B, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_BATTCELLVOLT100_14B},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_RAPIDES_SIG_VITM, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_DONNEES_BSI_RAPIDES__VITM},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_RAPIDES_SIG_VITV, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_VITV},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_RAPIDES_SIG_DIST, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DIST},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_RAPIDES_SIG_CONSO, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_CONSO},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_RAPIDES_SIG_SECU_VITV, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_SECU_VITV},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_SDCM_REQ_SIG_RQ_HFA_BUZZER_ACTIVATION, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_RQ_HFA_BUZZER_ACTIVATION},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_ON_3, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_ON_3},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_LU_3, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_LU_3},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_MA_3, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_MA_3},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_ME_3, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_ME_3},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_JE_3, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_JE_3},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_VE_3, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_VE_3},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_SA_3, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_SA_3},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_DI_3, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_DI_3},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_H_3, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_H_3},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_ON_4, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_ON_4},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_LU_4, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_LU_4},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_MA_4, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_MA_4},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_ME_4, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_ME_4},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_JE_4, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_JE_4},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_VE_4, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_VE_4},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_SA_4, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_SA_4},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_DI_4, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_DI_4},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_2_SIG_MENU_CLIM_PRECOND_H_4, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_H_4},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_IS_DAT_ABR_SIG_REGUL_ABR, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_REGUL_ABR},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_RMS3_VCU_SIG_HV_BATT_NB_CELL_VOLT_MAX, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HV_BATT_NB_CELL_VOLT_MAX},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_RMS3_VCU_SIG_HV_BATT_CELL_VOLT_MAX, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HV_BATT_CELL_VOLT_MAX},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_RMS3_VCU_SIG_HV_BATT_NB_CELL_VOLT_MIN, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HV_BATT_NB_CELL_VOLT_MIN},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_RMS3_VCU_SIG_HV_BATT_CELL_VOLT_MIN, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HV_BATT_CELL_VOLT_MIN},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_LENTES_SIG_PARC_USINE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_PARC_USINE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_LENTES_SIG_ETAT_PRINCIP_SEV, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ETAT_PRINCIP_SEV},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_LENTES_SIG_ETAT_GMP, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ETAT_GMP},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_LENTES_SIG_TEAU, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_TEAU},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_LENTES_SIG_KM_TOTAL, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_KM_TOTAL},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_LENTES_SIG_T_EXT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_T_EXT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_LENTES_SIG_ETAT_MA, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ETAT_MA},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_LENTES_SIG_TYPE_DIR, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_TYPE_DIR},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_LENTES_SIG_ETAT_CLIGNOTANTS, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ETAT_CLIGNOTANTS},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_18_SIG_DOOR_LOCK_STATE_BW, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DOOR_LOCK_STATE_BW},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_18_SIG_DOOR_LOCK_STATE_FD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DOOR_LOCK_STATE_FD},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_18_SIG_DOOR_LOCK_STATE_FP, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DOOR_LOCK_STATE_FP},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_18_SIG_DOOR_LOCK_STATE_RL, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DOOR_LOCK_STATE_RL},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_18_SIG_DOOR_LOCK_STATE_RR, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DOOR_LOCK_STATE_RR},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_VOL_SIG_ANGLE_VOLANT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ANGLE_VOLANT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_VOL_SIG_FLG_INIT_AVOL, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_FLG_INIT_AVOL},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_VOL_SIG_FLG_AVOL_ICN, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_FLG_AVOL_ICN},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_JOURNAL_ALERTES_SIG_NUMERO_BLOC, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_NUMERO_BLOC},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_JOURNAL_ALERTES_SIG_NB_BLOC, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_NB_BLOC},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_JOURNAL_ALERTES_SIG_ACCES_JDA, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ACCES_JDA},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_JOURNAL_ALERTES_SIG_ALERTES, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ALERTES},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_FEUX_POS, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_FEUX_POS},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_FEUX_CROIS, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_CDE_CMB_SIGNALISATION__FEUX_CROIS},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_FEUX_ROUTE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_CDE_CMB_SIGNALISATION__FEUX_ROUTE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_FEUX_ABAV, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_FEUX_ABAV},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_FEUX_ABAR, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_FEUX_ABAR},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_CLIGNO_D, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_CLIGNO_D},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_CLIGNO_G, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_CLIGNO_G},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_FEUX_DIURNES, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_FEUX_DIURNES},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_ALLUM_FLECHE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ALLUM_FLECHE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_SERVICE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_SERVICE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_STOP, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_STOP},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_FRPK, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_FRPK},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_ESPACT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ESPACT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_MINC, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MINC},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_CMB_SIGNALISATION_SIG_OUCC, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_OUCC},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_RMS5_VCU_SIG_PEM_ESTIM_ELEC_POWER, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_PEM_ESTIM_ELEC_POWER},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_RMS5_VCU_SIG_BMS_REMAININGBATTCAPACITY, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_REMAININGBATTCAPACITY},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_RTAB_SIG_DISPO_ETAT_RECHARGE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DISPO_ETAT_RECHARGE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_RTAB_SIG_ETAT_MENU_RTAB_TYPE_RECH, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ETAT_MENU_RTAB_TYPE_RECH},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_RTAB_SIG_ETAT_MENU_CHARGE_LIMIT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ETAT_MENU_CHARGE_LIMIT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_RTAB_SIG_MENU_RTAB_ENERGY_RECOVER, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MENU_RTAB_ENERGY_RECOVER},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_RTAB_SIG_MENU_RTAB_REC_H_DEBUT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MENU_RTAB_REC_H_DEBUT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_BSI_TEMP_NIVEAU_SIG_T_HUILE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_T_HUILE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_BSI_TEMP_NIVEAU_SIG_NIV_CRB, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_NIV_CRB},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_BSI_TEMP_NIVEAU_SIG_NIV_HUILE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_NIV_HUILE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_CDE_COMBINE_TEMOINS_SIG_DMD_ALLUMAGE_FA, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DMD_ALLUMAGE_FA},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_CDE_COMBINE_TEMOINS_SIG_DMD_ALLUM_AFIL, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DMD_ALLUM_AFIL},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_3_SIG_ACCEL_LONGI_CALIB, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ACCEL_LONGI_CALIB},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_3_SIG_ACCEL_LONGI_ROUES, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ACCEL_LONGI_ROUES},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_3_SIG_COUPLE_REEL, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_COUPLE_REEL},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_3_SIG_VITESSE_LACET, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_CDE_BSRF_3__VITESSE_LACET},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_4_SIG_EFCMNT_PDLE_ACCEL, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_EFCMNT_PDLE_ACCEL},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_4_SIG_ETAT_CHARGE_BATTERIE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ETAT_CHARGE_BATTERIE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_4_SIG_PRESSION_MAITRE_CYL, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_PRESSION_MAITRE_CYL},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_4_SIG_U_BATT_BECB, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_U_BATT_BECB},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_COMBINE_3_SIG_ENT_PUSH_LKA, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ENT_PUSH_LKA},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_COMBINE_3_SIG_REQ_HEATING_STRWHL, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_REQ_HEATING_STRWHL},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_ARTIV_ET_HY_SIG_LKA_RIGHT_LINE_INFO, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_LKA_RIGHT_LINE_INFO},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_ARTIV_ET_HY_SIG_LKA_LEFT_LINE_INFO, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_LKA_LEFT_LINE_INFO},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_5_SIG_STATUS_SOC, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_STATUS_SOC},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_IVC_D_SIG_DRIVER_DETECT_CHANGE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DRIVER_DETECT_CHANGE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_VCU_CTRL_INPUT_201h_SIG_HVBAT_CHARGING_STATUS, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_VCU_CTRL_INPUT_201h__HVBAT_CHARGING_STATUS},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_VCU_CTRL_INPUT_201h_SIG_VCU_CTRL_GEAR_POS_INFO, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_VCU_CTRL_GEAR_POS_INFO},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PROFILS_2_SIG_FCT_PRIVACY_MODE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_FCT_PRIVACY_MODE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PROFILS_2_SIG_DISPO_UNITES_LANGUE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DISPO_UNITES_LANGUE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PROFILS_2_SIG_LANGUE_VHL_2, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_LANGUE_VHL_2},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PROFILS_2_SIG_Authorization_install, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_Authorization_install},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_INFOS_GEN_ODB_SIG_CONSO_INSTANTANEE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_CONSO_INSTANTANEE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_INFOS_GEN_ODB_SIG_AUTONOMIE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_AUTONOMIE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ACC_XVV_IHM_ETAT_SIG_VIT_CONS_LVV_RVV, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_VIT_CONS_LVV_RVV},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ACC_XVV_IHM_ETAT_SIG_FONCT_ACT_LVV_RVV, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_FONCT_ACT_LVV_RVV},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_RMS2_VCU_SIG_HV_BATT_SOC, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HV_BATT_SOC},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_LENTES_2_SIG_ETAT_RESEAU_ELEC, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ETAT_RESEAU_ELEC},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_LENTES_2_SIG_MODE_CONFIG_VHL, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MODE_CONFIG_VHL},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_LENTES_2_SIG_CPT_TEMPOREL, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_CPT_TEMPOREL},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_LENTES_2_SIG_ETAT_COFFRE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ETAT_COFFRE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_LENTES_2_SIG_ETAT_CPO_COND, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ETAT_CPO_COND},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_LENTES_2_SIG_CONTACT_FREIN1, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_CONTACT_FREIN1},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_LENTES_2_SIG_CTX_JDD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_CTX_JDD},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_LENTES_2_SIG_COMPTEUR_RAZ_GCT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_COMPTEUR_RAZ_GCT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_LENTES_2_SIG_ON_REFUSE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ON_REFUSE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_LENTES_2_SIG_ETAT_CPO_ARD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ETAT_CPO_ARD},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_LENTES_2_SIG_ETAT_CPO_ARG, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ETAT_CPO_ARG},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_LENTES_2_SIG_ETAT_CPO_COND_REPLI, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ETAT_CPO_COND_REPLI},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_LENTES_2_SIG_ETAT_CPO_PASS, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ETAT_CPO_PASS},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_LENTES_2_SIG_ETAT_CPO_LUNETTE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ETAT_CPO_LUNETTE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_16_SIG_HV_BATT_REAL_CURR_HD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HV_BATT_REAL_CURR_HD},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_16_SIG_HV_BATT_REAL_VOLT_HD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_CDE_BSRF_16_HV_BATT_REAL_VOLT_HD},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_16_SIG_HV_BATT_SOH_CAPA_HD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HV_BATT_SOH_CAPA_HD},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_16_SIG_HV_BATT_SOH_RES_HD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_CDE_BSRF_16_HV_BATT_SOH_RES_HD},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_OBFCM_CMM_1_SIG_DIST_VHL_TOTAL, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DIST_VHL_TOTAL},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_OBFCM_CMM_1_SIG_VOL_FUEL_CONSO_TOTAL, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_VOL_FUEL_CONSO_TOTAL},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PROFILS_SIG_UNITE_DISTANCE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_UNITE_DISTANCE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PROFILS_SIG_UNITE_CONSO, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_UNITE_CONSO},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PROFILS_SIG_UNITE_VOLUME, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_UNITE_VOLUME},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PROFILS_SIG_UNITE_TEMPERATURE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_BSI_INF_PROFILS__UNITE_TEMPERATURE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PROFILS_SIG_DISPO_PARAM, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DISPO_PARAM},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PROFILS_SIG_FCT_MENU_ILV_ILV, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_BSI_INF_PROFILS__FCT_MENU_ILV_ILV},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_INFO_IHM_SIG_VIT_A_AFFICHER_ILV, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_VIT_A_AFFICHER_ILV},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_INFO_IHM_SIG_INFO_CMDM_MODE_VHL, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_INFO_CMDM_MODE_VHL},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_LENTES_3_SIG_MODE_HEURE_CLIENT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MODE_HEURE_CLIENT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_LENTES_3_SIG_ANNEE_HORLOGE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ANNEE_HORLOGE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_LENTES_3_SIG_ETAT_CONDA, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ETAT_CONDA},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_LENTES_3_SIG_AFFICHAGE_HORLOGE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_AFFICHAGE_HORLOGE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_LENTES_3_SIG_MOIS_HORLOGE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MOIS_HORLOGE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_LENTES_3_SIG_JOUR_HORLOGE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_JOUR_HORLOGE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_LENTES_3_SIG_HEURE_HORLOGE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HEURE_HORLOGE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_LENTES_3_SIG_MINUTE_HORLOGE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MINUTE_HORLOGE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_LENTES_3_SIG_ETAT_CONDA_OUV_AR, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ETAT_CONDA_OUV_AR},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_LENTES_3_SIG_ETAT_SELECTIVITE_COND, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ETAT_SELECTIVITE_COND},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_UC_FREIN_5ED_SIG_ETAT_IND_ROUE_ARD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ETAT_IND_ROUE_ARD},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_UC_FREIN_5ED_SIG_ETAT_IND_ROUE_ARG, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_UC_FREIN_5ED__ETAT_IND_ROUE_ARG},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_UC_FREIN_5ED_SIG_ETAT_IND_ROUE_AVD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_UC_FREIN_5ED__ETAT_IND_ROUE_AVD},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_UC_FREIN_5ED_SIG_ETAT_IND_ROUE_AVG, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_UC_FREIN_5ED__ETAT_IND_ROUE_AVG},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_REMOTE_ACTION_REP_SIG_REMOTE_IMMO_RESET, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_REMOTE_IMMO_RESET},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_REMOTE_ACTION_REP_SIG_REMOTE_IMMO_STATUS, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_REMOTE_IMMO_STATUS},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_REMOTE_ACTION_REP_SIG_TURN_LIGHTS_STATUS, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_TURN_LIGHTS_STATUS},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_REMOTE_ACTION_REP_SIG_HORN_STATUS, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HORN_STATUS},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_REMOTE_ACTION_REP_SIG_REMOTE_LOCK_UNLOCK_STAT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_REMOTE_ACTION_REP__REMOTE_LOCK_UNLOCK_STAT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_REMOTE_ACTION_REP_SIG_RP_LOCK_UNLOCK_REM_GEN2, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_RP_LOCK_UNLOCK_REM_GEN2},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_TIME_STAMP_SECURE_CLOCK_SIG_TISTAMPSECURECLKYR, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_TISTAMPSECURECLKYR},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_TIME_STAMP_SECURE_CLOCK_SIG_TISTAMPSECURECLKMTH, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_TISTAMPSECURECLKMTH},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_TIME_STAMP_SECURE_CLOCK_SIG_TISTAMPSECURECLKDAY, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_TISTAMPSECURECLKDAY},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_TIME_STAMP_SECURE_CLOCK_SIG_TISTAMPSECURECLKHR, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_TISTAMPSECURECLKHR},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_TIME_STAMP_SECURE_CLOCK_SIG_TISTAMPSECURECLKMINS, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_TISTAMPSECURECLKMINS},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_TIME_STAMP_SECURE_CLOCK_SIG_TISTAMPSECURECLKSEC1, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_TISTAMPSECURECLKSEC1},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_LID_PROBETEMP, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_NUMBER},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP8, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP8},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP50, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP50},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP43, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP43},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP36, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP36},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP29, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP29},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP22, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP22},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP15, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP15},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP1, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP1},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP9, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP9},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP51, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP51},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP44, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP44},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP37, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP37},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP30, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP30},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP23, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP23},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP2, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP2},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP16, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP16},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP52, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP52},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP45, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP45},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP38, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP38},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP31, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP31},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP3, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP3},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP24, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP24},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP17, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP17},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP10, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP10},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP53, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP53},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP46, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP46},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP4, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP4},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP39, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP39},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP32, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP32},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP25, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP25},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP18, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP18},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP11, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP11},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP54, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP54},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP5, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP5},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP47, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP47},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP40, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP40},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP33, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP33},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP26, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP26},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP19, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP19},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP12, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP12},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP6, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP6},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP48, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP48},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP41, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP41},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP34, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP34},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP27, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP27},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP20, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP20},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP13, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP13},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP7, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP7},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP49, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP49},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP42, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP42},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP35, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP35},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP28, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP28},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP21, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP21},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_DYN_TBMU3F4_SIG_BMS_PROBETEMP14, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_PROBETEMP14},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_VIN_VIS_SIG_VIS_1, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_VIS_1},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_VIN_VIS_SIG_VIS_2, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_VIS_2},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_VIN_VIS_SIG_VIS_3, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_VIS_3},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_VIN_VIS_SIG_VIS_4, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_VIS_4},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_VIN_VIS_SIG_VIS_5, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_VIS_5},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_VIN_VIS_SIG_VIS_6, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_VIS_6},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_VIN_VIS_SIG_VIS_7, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_VIS_7},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_VIN_VIS_SIG_VIS_8, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_VIS_8},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_15_SIG_VILL_ROUTE_ET_4POS, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_VILL_ROUTE_ET_4POS},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_15_SIG_DRIVER_CAMERA_FAILURE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DRIVER_CAMERA_FAILURE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_15_SIG_HV_BATT_TEMP_AVG, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HV_BATT_TEMP_AVG},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_15_SIG_ETAT_GMP_HYB, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ETAT_GMP_HYB},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_15_SIG_PEM_SPEED_HD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_PEM_SPEED_HD},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_15_SIG_PILOTAGE_PLAF1_FONC, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_PILOTAGE_PLAF1_FONC},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_REMOTE_ACTION_STATUS_SIG_P_ACTI_BREAK_IN_NOTIF, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_P_ACTI_BREAK_IN_NOTIF},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_REMOTE_ACTION_STATUS_SIG_ALARM_MONITORING_STATE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ALARM_MONITORING_STATE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_REMOTE_ACTION_STATUS_SIG_KEY_LEARNING_ALARM, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_KEY_LEARNING_ALARM},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_REMOTE_ACTION_STATUS_SIG_IMOBNREQACPTD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_IMOBNREQACPTD},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_REMOTE_ACTION_STATUS_SIG_UNAUTHENTDSTRTG, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_UNAUTHENTDSTRTG},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_SIG_DISPO_ETAT_PRECOND, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DISPO_ETAT_PRECOND},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_SIG_RETOUR_ETAT_PRECOND, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_BSI_INF_PRG_CLIM__RETOUR_ETAT_PRECOND},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_SIG_ETAT_MENU_CLIM_PREC_ASAP, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ETAT_MENU_CLIM_PREC_ASAP},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_ON_1, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_ON_1},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_LU_1, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_LU_1},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_MA_1, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_MA_1},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_ME_1, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_ME_1},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_JE_1, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_JE_1},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_VE_1, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_VE_1},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_SA_1, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_SA_1},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_DI_1, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_DI_1},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_H_1, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_H_1},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_ON_2, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_ON_2},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_LU_2, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_LU_2},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_MA_2, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_MA_2},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_ME_2, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_ME_2},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_JE_2, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_JE_2},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_VE_2, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_VE_2},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_SA_2, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_SA_2},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_DI_2, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_DI_2},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_PRG_CLIM_SIG_MENU_CLIM_PRECOND_H_2, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MENU_CLIM_PRECOND_H_2},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_6_SIG_CONTACT_FREIN_PRK, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_CONTACT_FREIN_PRK},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_6_SIG_ETAT_EMB_COMP, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ETAT_EMB_COMP},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_6_SIG_RAP_BV_ENGAGE_MECA, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_RAP_BV_ENGAGE_MECA},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_6_SIG_RAP_ENGAGE_CALCULE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_RAP_ENGAGE_CALCULE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_6_SIG_S_LVAV, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_S_LVAV},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_SC_FPAS_RPAS_INFO_BCM_2F1h_SIG_BAR_SECT_RIGHT_FPAS, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BAR_SECT_RIGHT_FPAS},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_SC_FPAS_RPAS_INFO_BCM_2F1h_SIG_BAR_SECT_CENTER_LEFT_FPAS, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BAR_SECT_CENTER_LEFT_FPAS},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_SC_FPAS_RPAS_INFO_BCM_2F1h_SIG_FPAS_ACTIVATION_STATUS, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_FPAS_ACTIVATION_STATUS},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_SC_FPAS_RPAS_INFO_BCM_2F1h_SIG_BAR_SECT_LEFT_RPAS, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BAR_SECT_CENTER_LEFT_RPAS},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_SC_FPAS_RPAS_INFO_BCM_2F1h_SIG_BAR_SECT_CENTER_LEFT_RPAS, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BAR_SECT_CENTER_LEFT_RPAS},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_SC_FPAS_RPAS_INFO_BCM_2F1h_SIG_RPAS_ACTIVATION_STATUS, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_RPAS_ACTIVATION_STATUS},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_SC_FPAS_RPAS_INFO_BCM_2F1h_SIG_BAR_SECT_RIGHT_RPAS, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BAR_SECT_RIGHT_RPAS},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_SC_FPAS_RPAS_INFO_BCM_2F1h_SIG_BAR_SECT_LEFT_FPAS, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BAR_SECT_LEFT_FPAS},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_SC_FPAS_RPAS_INFO_BCM_2F1h_SIG_BAR_SECT_CENTER_RIGHT_RPAS, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BAR_SECT_CENTER_RIGHT_RPAS},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_SC_FPAS_RPAS_INFO_BCM_2F1h_SIG_BAR_SECT_CENTER_RIGHT_FPAS, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BAR_SECT_CENTER_RIGHT_FPAS},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_SC_DRV_INDIC_BCM_2F2h_SIG_REQ_VOL_CTRL, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_REQ_VOL_CTRL},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_SC_DRV_INDIC_BCM_2F2h_SIG_BCCM_FUEL_TYPE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BCCM_FUEL_TYPE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_LENTES_4_SIG_KILOMETRAGE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_KILOMETRAGE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DONNEES_BSI_LENTES_4_SIG_ETAT_MT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ETAT_MT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_INFOS_ODB_ZEV_SIG_AUTONOMIE_ZEV, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_AUTONOMIE_ZEV},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_INFOS_ODB_ZEV_SIG_RTAB_CHRG_REMAINING_TIME, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_RTAB_CHRG_REMAINING_TIME},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_INFOS_ODB_ZEV_SIG_DMDM_RTAB_RECHRG_H_DEBUT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DMDM_RTAB_RECHRG_H_DEBUT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_INFOS_ODB_ZEV_SIG_DMDM_RTAB_TYPE_RECHRG, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DMDM_RTAB_TYPE_RECHRG},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_ID_CDE_COMBINE_TEMOINS_2_SIG_P_TEM_LED_BAS_NIV_BATT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_P_TEM_LED_BAS_NIV_BATT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_INFO_IHM_5_SIG_CONSO_TRIP_CFT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_CONSO_TRIP_CFT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_INFO_IHM_5_SIG_CONSO_TRIP_ELEC_PWT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_CONSO_TRIP_ELEC_PWT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_INFO_IHM_5_SIG_CONSO_TRIP_ELEC_PWT_REGE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_CONSO_TRIP_ELEC_PWT_REGE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_INFO_IHM_5_SIG_CONSO_TRIP_OTHER, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_CONSO_TRIP_OTHER},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_7_SIG_RIGHT_LINE_DETECTION_LKA, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_LEFT_LINE_DETECTION_LKA},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_7_SIG_CDE_CLG_ET_HDC, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_CDE_CLG_ET_HDC},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_7_SIG_CHMSL_STOP_CMD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_CHMSL_STOP_CMD},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_7_SIG_DIAG_LB_L, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DIAG_LB_L},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_7_SIG_DIAG_LB_R, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DIAG_LB_R},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_7_SIG_DMD_COMMUT_FEUX, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DMD_COMMUT_FEUX},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_7_SIG_ACPK_VALIDATION_DEMAND, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ACPK_VALIDATION_DEMAND},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_7_SIG_AUTO_LOW_BEAM_CMD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_AUTO_LOW_BEAM_CMD},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_7_SIG_LEFT_LINE_TYPE_EXT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_LEFT_LINE_TYPE_EXT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_7_SIG_ETAT_ESSUYAGE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_CDE_BSRF_7__ETAT_ESSUYAGE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_7_SIG_NUM_VITESSE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_CDE_BSRF_7__NUM_VITESSE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_7_SIG_OUV_CAPOT_ALE_EVE_US, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_OUV_CAPOT_ALE_EVE_US},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_7_SIG_POS_LEVIER_P_N, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_POS_LEVIER_P_N},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_7_SIG_RIGHT_LINE_TYPE_EXT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_RIGHT_LINE_TYPE_EXT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_7_SIG_TEMP_EAU_MOT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_TEMP_EAU_MOT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_VIN_WMI_SIG_WMI_1, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_WMI_1},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_VIN_WMI_SIG_WMI_2, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_WMI_2},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_VIN_WMI_SIG_WMI_3, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_WMI_3},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_14_SIG_TEMP_AIR_MOT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_TEMP_AIR_MOT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_14_SIG_HV_BATT_SOE_HD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_CDE_BSRF_14_HV_BATT_SOE_HD},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_V2_TCUA_349_SIG_POS_LEVIER_BV, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_POS_LEVIER_BV_TCU},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_CLIM_AV_SIG_DISTRIBUTION_AVG, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DISTRIBUTION_AVG},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ETAT_CLIM_AV_SIG_DISTRIBUTION_AVD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DISTRIBUTION_AVD},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_SC_DRV_INFO_BCM_352h_SIG_DRV_INFO_BONNET, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DRV_INFO_BONNET},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_CFG_SIG_PRES_PRIVACY_MODE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_PRES_PRIVACY_MODE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_CFG_SIG_AFF_MENU_CLIM_PRECOND, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_AFF_MENU_CLIM_PRECOND},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_INF_CFG_SIG_AFF_MENU_RTAB_RECHARGE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_AFF_MENU_RTAB_RECHARGE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_INFO_IHM_3_SIG_RECHARGE_HMI_STATE_EVO, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_RECHARGE_HMI_STATE_EVO},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_8_SIG_APPEL_PH_ET_HDC, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_APPEL_PH_ET_HDC},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_8_SIG_CDE_ESV, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_CDE_BSRF_8__CDE_ESV},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_8_SIG_CDE_ESV_AR, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_CDE_BSRF_8__CDE_ESV_AR},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_8_SIG_ETAT_ANTIBR_AR, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ETAT_ANTIBR_AR},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_8_SIG_MINI_CARB, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MINI_CARB},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_13_SIG_REM_REAL_TRQ, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_REM_REAL_TRQ},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_13_SIG_DMDP_GAV_EJECT_TRAPPE_CARB, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DMDP_GAV_EJECT_TRAPPE_CARB},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_13_SIG_DMD_REINIT_ALL_PARAM, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DMD_REINIT_ALL_PARAM},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_13_SIG_PRECOND_REQ_STATUS, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_PRECOND_REQ_STATUS},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_BSI_OTA_SIG_OTA_UP_TYP, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_OTA_UP_TYP},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_ABR_38D_SIG_VITESSE_VEHICULE_ROUES, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_VITESSE_VEHICULE_ROUES},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_ABR_38D_SIG_DISTANCE_ROUES, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DISTANCE_ROUES},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_HDC_SIG_ETAT_FONCT_LVV_RVV, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ETAT_FONCT_LVV_RVV},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_SIG_RECHARGE_HMI_STATE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_RECHARGE_HMI_STATE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_SIG_SIGN_IVC, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_SIGN_IVC},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_SIG_PEM_ENGINE_RPM, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_PEM_ENGINE_RPM},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_INFOS_ODB_ZEV_2_SIG_CONSO_MOY_ZEV_1, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_CONSO_MOY_ZEV_1},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_INFOS_ODB_ZEV_2_SIG_CONSO_MOY_ZEV_2, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_CONSO_MOY_ZEV_2},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_INFOS_ODB_ZEV_2_SIG_CONSO_MOY_ZEV_3, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_CONSO_MOY_ZEV_3},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_INFOS_ODB_ZEV_2_SIG_CONSO_MOY_ZEV_4, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_CONSO_MOY_ZEV_4},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_INFOS_ODB_ZEV_2_SIG_CONSO_MOY_ZEV_5, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_CONSO_MOY_ZEV_5},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_INFOS_ODB_ZEV_2_SIG_CONSO_MOY_ZEV_6, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_CONSO_MOY_ZEV_6},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_INFOS_ODB_ZEV_2_SIG_CONSO_MOY_TRAJ, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_CONSO_MOY_TRAJ},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_INFOS_ODB_ZEV_2_SIG_CONSO_MOY_ZEV_TRAJ, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_CONSO_MOY_ZEV_TRAJ},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_INFOS_ODB_ZEV_2_SIG_RTAB_ZEV_RANGE_CHRG_RATE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_RTAB_ZEV_RANGE_CHRG_RATE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_9_SIG_POS_LEVIER_BV, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_POS_LEVIER_BV},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_9_SIG_ROT_1_CRAN_ESS, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ROT_1_CRAN_ESS},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_9_SIG_ROT_2_CRAN_ESS, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ROT_2_CRAN_ESS},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_9_SIG_SEC_LEFT_LINE_DETEC_LKA, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_SEC_LEFT_LINE_DETEC_LKA},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_9_SIG_SEC_LEFT_LINE_TYPE_EXT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_SEC_LEFT_LINE_TYPE_EXT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_9_SIG_SEC_RIGHT_LINE_DETEC_LKA, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_SEC_RIGHT_LINE_DETEC_LKA},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_9_SIG_SEC_RIGHT_LINE_TYPE_EXT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_SEC_RIGHT_LINE_TYPE_EXT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_VIN_VDS_SIG_VDS_1, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_VDS_1},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_VIN_VDS_SIG_VDS_2, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_VDS_2},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_VIN_VDS_SIG_VDS_3, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_VDS_3},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_VIN_VDS_SIG_VDS_4, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_VDS_4},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_VIN_VDS_SIG_VDS_5, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_VDS_5},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_VIN_VDS_SIG_VDS_6, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_VDS_6},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_12_SIG_DMD_AUTO_DRVRSEATHEATG, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DMD_AUTO_DRVRSEATHEATG},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_12_SIG_DMD_AUTO_PASSSEATHEATG, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DMD_AUTO_PASSSEATHEATG},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_12_SIG_RVM_FOLDING_LOCAL_RQST, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_RVM_FOLDING_LOCAL_RQST},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_12_SIG_BOUC_CEINT_AR2D, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BOUC_CEINT_AR2D},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_12_SIG_BOUC_CEINT_AR2G, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BOUC_CEINT_AR2G},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_12_SIG_BOUC_CEINT_AR2MIL, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BOUC_CEINT_AR2MIL},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_12_SIG_BOUC_CEINT_COND, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BOUC_CEINT_COND},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_12_SIG_BOUC_CEINT_PASS, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BOUC_CEINT_PASS},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_12_SIG_BOUC_CEINT_AR3D, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BOUC_CEINT_AR3D},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_12_SIG_BOUC_CEINT_AR3G, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BOUC_CEINT_AR3G},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_12_SIG_BOUC_CEINT_AVMIL, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BOUC_CEINT_AVMIL},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DAT_TBMU_494_SIG_TOTAL_HV_BATT_NEG_QTY_CURR, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_TOTAL_HV_BATT_NEG_QTY_CURR},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DAT_TBMU_494_SIG_TOTAL_HV_BATT_POSITIVE_ENERGY, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_TOTAL_HV_BATT_POSITIVE_ENERGY},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DAT_TBMU_494_SIG_TOTAL_HV_BATT_NEGATIVE_ENERGY, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_DAT_TBMU_494_TOTAL_HV_BATT_NEGATIVE_ENERGY},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DAT_TBMU_494_SIG_TIME_HV_BATT_OVER_CH_PWR, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_TIME_HV_BATT_OVER_CH_PWR},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DAT_TBMU_494_SIG_TIME_HV_BATT_OVER_DCH_PWR, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_TIME_HV_BATT_OVER_DCH_PWR},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_INFOS_ODB_ZEV_3_SIG_DIST_PARCOURUE_TRAJET, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DIST_PARCOURUE_TRAJET},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_INFOS_ODB_ZEV_3_SIG_AUXILIARY_POWER, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_AUXILIARY_POWER},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS5_ETAT_TIM_SIG_PRESENCE_RQUE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_PRESENCE_RQUE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_INFOS_HYBRIDE_SIG_SOC_BATT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_SOC_BATT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_INFOS_STT_ET_HY_SIG_ETAT_MEL, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ETAT_MEL},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_INFOS_STT_ET_HY_SIG_ETAT_MELAV, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ETAT_MELAV},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_INFOS_MAINTENANCE_EV_SIG_TYPE_MAINT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_TYPE_MAINT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_INFOS_MAINTENANCE_EV_SIG_TYPE_MAINT_2, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_TYPE_MAINT_2},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_INFOS_MAINTENANCE_EV_SIG_PICTO_CLE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_PICTO_CLE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_INFOS_MAINTENANCE_EV_SIG_AFF_MAINT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_AFF_MAINT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_INFOS_MAINTENANCE_EV_SIG_SIGN_MAINT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_SIGN_MAINT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_INFOS_MAINTENANCE_EV_SIG_SIGN_ECHEANCE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_SIGN_ECHEANCE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_INFOS_MAINTENANCE_EV_SIG_NB_JOUR_MAINTENANCE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_NB_JOUR_MAINTENANCE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_INFOS_MAINTENANCE_EV_SIG_K_MAINT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_K_MAINT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_10_SIG_ETAT_BV_FREEWHEELING, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_ETAT_BV_FREEWHEELING},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_10_SIG_DMD_AAF, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DMD_AAF},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_10_SIG_LEFT_LINE_DETECTION_LKA, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_RIGHT_LINE_DETECTION_LKA},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_10_SIG_VILL_ROUTE_ET_HDC, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_VILL_ROUTE_ET_HDC},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_10_SIG_DYN_SLOPE_VALUE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DYN_SLOPE_VALUE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_CDE_BSRF_10_SIG_NIV_HUILE_MOT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_NIV_HUILE_MOT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DYN_CMM_SIG_REGIME_MOTEUR, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_REGIME_MOTEUR},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DYN_CMM_SIG_VOLONTE_COND, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_VOLONTE_COND},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_BCM_412_SIG_MARCHE_AR_TCUM, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MARCHE_AR_TCUM},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_BCM_412_SIG_DRV_INFO_BOOT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DRV_INFO_BOOT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DAT_TBMU_434_SIG_TIME_HV_BATT_HIGH_VOLTAGE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_TIME_HV_BATT_HIGH_VOLTAGE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DAT_TBMU_434_SIG_TIME_HV_BATT_HIGH_TEMP_HIGH_SOC, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_TIME_HV_BATT_HIGH_TEMP_HIGH_SOC},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DAT_TBMU_434_SIG_TIME_HV_BATT_HIGH_TEMP_LOW_SOC, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_TIME_HV_BATT_HIGH_TEMP_LOW_SOC},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DAT_TBMU_434_SIG_TOTAL_HV_BATT_NEG_QTY_CURR_PLUG, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_TOTAL_HV_BATT_NEG_QTY_CURR_PLUG},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_SC_INFO_BCM_442h_SIG_KEY_POS, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_KEY_POS},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_SC_INFO_BCM_442h_SIG_VCU_CHARG_TYPE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_SC_INFO_BCM_442h_VCU_CHARG_TYPE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_SC_INFO_BCM_442h_SIG_CHIME_MUTE_RES, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_CHIME_MUTE_RES},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_SC_INFO_BCM_442h_SIG_FATC_CABIN_TEMPERATURE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_FATC_CABIN_TEMPERATURE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DAT_TBMU_454_SIG_MAIN_RELAY_ACTUATION_COUNTER, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_MAIN_RELAY_ACTUATION_COUNTER},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DAT_TBMU_454_SIG_DC_CHARGE_RELAY_ACTUATION_COUNT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DC_CHARGE_RELAY_ACTUATION_COUNT},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DAT_TBMU_454_SIG_TIME_HV_BATT_OVER_TEMPERATURE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_TIME_HV_BATT_OVER_TEMPERATURE},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_DAT_TBMU_454_SIG_TOTAL_HV_BATT_POS_QTY_CURR, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_TOTAL_HV_BATT_POS_QTY_CURR},
			//{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_ACK_EVT_DEF_SIG_REP_UCE,C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_NUMBER},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_NEW_JDD_PEPS_481_SIG_NOMBRE_TRAMES, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_NUMBER},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_NEW_JDD_PEPS_481_SIG_NUMERO_TRAME, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_NUMBER},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_NEW_JDD_PEPS_481_SIG_ETAT_DTC, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_NUMBER},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_NEW_JDD_PEPS_481_SIG_TYPE_MESSAGE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_NUMBER},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_NEW_JDD_PEPS_481_SIG_KILOMETRAGE_JDD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_NUMBER},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_NEW_JDD_PEPS_481_SIG_CODES_DEFAUT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_NUMBER},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_NEW_JDD_PEPS_481_SIG_SITUATION_VIE_JDD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_NUMBER},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_NEW_JDD_PEPS_481_SIG_REFERENCE_HORAIRE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_NUMBER},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_V2_BV_489_SIG_POS_LEVIER_BV_AFFICH, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_NUMBER},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_CMF_48A_SIG_NOMBRE_TRAMES, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_NUMBER},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_CMF_48A_SIG_NUMERO_TRAME, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_NUMBER},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_CMF_48A_SIG_ETAT_DTC, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_NUMBER},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_CMF_48A_SIG_TYPE_MESSAGE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_NUMBER},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_CMF_48A_SIG_KILOMETRAGE_JDD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_NUMBER},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_CMF_48A_SIG_CODES_DEFAUT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_NUMBER},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_CMF_48A_SIG_SITUATION_VIE_JDD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_NUMBER},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_CMF_48A_SIG_REFERENCE_HORAIRE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_NUMBER},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_HS1_OBFCM_CMM_5_SIG_TOT_ENERGY_ACCUMULATION, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_TOT_ENERGY_ACCUMULATION},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_RMS6_VCU_543_SIG_BMS_RESTBATTENERGY, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_RESTBATTENERGY},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_RMS6_VCU_543_SIG_Flag_BattEnergy_Extd, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_Flag_BattEnergy_Extd},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_RMS6_VCU_543_SIG_BMS_TOTALBATTENERGY, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_BMS_TOTALBATTENERGY},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_NEW_JDD_OBC_DCDC_5B1_SIG_NOMBRE_TRAMES, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_PEPS_REFERENCE_HORAIRE_Mx01},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_NEW_JDD_OBC_DCDC_5B1_SIG_NUMERO_TRAME, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_NEW_JDD_OBC_DCDC_NUMERO_TRAME_Mx01},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_NEW_JDD_OBC_DCDC_5B1_SIG_ETAT_DTC, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_NEW_JDD_OBC_DCDC_ETAT_DTC_Mx},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_NEW_JDD_OBC_DCDC_5B1_SIG_TYPE_MESSAGE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_NEW_JDD_OBC_DCDC_TYPE_MESSAGE_Mx},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_NEW_JDD_OBC_DCDC_5B1_SIG_KILOMETRAGE_JDD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_NEW_JDD_OBC_DCDC_KILOMETRAGE_JDD_Mx02},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_NEW_JDD_OBC_DCDC_5B1_SIG_CODES_DEFAUT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_NEW_JDD_OBC_DCDC_CODES_DEFAUT_Mx01},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_NEW_JDD_OBC_DCDC_5B1_SIG_SITUATION_VIE_JDD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_NEW_JDD_OBC_DCDC_SITUATION_VIE_JDD_Mx02},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_NEW_JDD_OBC_DCDC_5B1_SIG_REFERENCE_HORAIRE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_NEW_JDD_OBC_DCDC_REFERENCE_HORAIRE_Mx01},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_EPLU_5B3_SIG_NOMBRE_TRAMES, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_EPLU_NOMBRE_TRAMES_Mx},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_EPLU_5B3_SIG_NUMERO_TRAME, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_EPLU_NUMERO_TRAME_Mx01},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_EPLU_5B3_SIG_ETAT_DTC, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_EPLU_ETAT_DTC_Mx},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_EPLU_5B3_SIG_TYPE_MESSAGE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_EPLU_TYPE_MESSAGE_Mx},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_EPLU_5B3_SIG_KILOMETRAGE_JDD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_EPLU_KILOMETRAGE_JDD_Mx02},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_EPLU_5B3_SIG_CODES_DEFAUT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_EPLU_CODES_DEFAUT_Mx01},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_EPLU_5B3_SIG_SITUATION_VIE_JDD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_EPLU_SITUATION_VIE_JDD_Mx02},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_EPLU_5B3_SIG_REFERENCE_HORAIRE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_EPLU_REFERENCE_HORAIRE_Mx01},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_VCU_5B4_SIG_NOMBRE_TRAMES, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_VCU_NOMBRE_TRAMES_Mx},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_VCU_5B4_SIG_NUMERO_TRAME, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_VCU_NUMERO_TRAME_Mx01},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_VCU_5B4_SIG_ETAT_DTC, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_VCU_ETAT_DTC_Mx},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_VCU_5B4_SIG_TYPE_MESSAGE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_VCU_TYPE_MESSAGE_Mx},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_VCU_5B4_SIG_KILOMETRAGE_JDD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_VCU_KILOMETRAGE_JDD_Mx02},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_VCU_5B4_SIG_CODES_DEFAUT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_VCU_CODES_DEFAUT_Mx01},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_VCU_5B4_SIG_SITUATION_VIE_JDD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_VCU_SITUATION_VIE_JDD_Mx02},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_VCU_5B4_SIG_REFERENCE_HORAIRE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_VCU_REFERENCE_HORAIRE_Mx01},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_MCU_5B5_SIG_NOMBRE_TRAMES, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_MCU_NOMBRE_TRAMES_Mx},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_MCU_5B5_SIG_NUMERO_TRAME, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_MCU_NUMERO_TRAME_Mx01},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_MCU_5B5_SIG_ETAT_DTC, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_MCU_ETAT_DTC_Mx},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_MCU_5B5_SIG_TYPE_MESSAGE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_MCU_TYPE_MESSAGE_Mx},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_MCU_5B5_SIG_KILOMETRAGE_JDD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_MCU_KILOMETRAGE_JDD_Mx02},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_MCU_5B5_SIG_CODES_DEFAUT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_MCU_CODES_DEFAUT_Mx01},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_MCU_5B5_SIG_SITUATION_VIE_JDD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_MCU_SITUATION_VIE_JDD_Mx02},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_MCU_5B5_SIG_REFERENCE_HORAIRE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_MCU_REFERENCE_HORAIRE_Mx01},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_UC_FREIN_5B6_SIG_NOMBRE_TRAMES, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_UC_FREIN_NOMBRE_TRAMES_Mx},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_UC_FREIN_5B6_SIG_NUMERO_TRAME, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_UC_FREIN_NUMERO_TRAME_Mx01},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_UC_FREIN_5B6_SIG_ETAT_DTC, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_UC_FREIN_ETAT_DTC_Mx},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_UC_FREIN_5B6_SIG_TYPE_MESSAGE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_UC_FREIN_TYPE_MESSAGE_Mx},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_UC_FREIN_5B6_SIG_KILOMETRAGE_JDD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_UC_FREIN_KILOMETRAGE_JDD_Mx02},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_UC_FREIN_5B6_SIG_CODES_DEFAUT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_UC_FREIN_CODES_DEFAUT_Mx01},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_UC_FREIN_5B6_SIG_SITUATION_VIE_JDD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_UC_FREIN_SITUATION_VIE_JDD_Mx02},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_UC_FREIN_5B6_SIG_REFERENCE_HORAIRE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_UC_FREIN_REFERENCE_HORAIRE_Mx01},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_TBMU_5BF_SIG_NOMBRE_TRAMES, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_TBMU_NOMBRE_TRAMES_Mx},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_TBMU_5BF_SIG_NUMERO_TRAME, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_TBMU_NUMERO_TRAME_Mx01},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_TBMU_5BF_SIG_ETAT_DTC, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_TBMU_ETAT_DTC_Mx},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_TBMU_5BF_SIG_TYPE_MESSAGE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_TBMU_TYPE_MESSAGE_Mx},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_TBMU_5BF_SIG_KILOMETRAGE_JDD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_TBMU_KILOMETRAGE_JDD_Mx02},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_TBMU_5BF_SIG_CODES_DEFAUT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_TBMU_CODES_DEFAUT_Mx01},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_TBMU_5BF_SIG_SITUATION_VIE_JDD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_TBMU_SITUATION_VIE_JDD_Mx02},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_TBMU_5BF_SIG_REFERENCE_HORAIRE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_TBMU_REFERENCE_HORAIRE_Mx01},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_ESM_5EA_SIG_NOMBRE_TRAMES, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_ESM_NOMBRE_TRAMES_Mx},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_ESM_5EA_SIG_NUMERO_TRAME, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_ESM_NUMERO_TRAME_Mx01},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_ESM_5EA_SIG_ETAT_DTC, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_ESM_ETAT_DTC_Mx},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_ESM_5EA_SIG_TYPE_MESSAGE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_ESM_TYPE_MESSAGE_Mx},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_ESM_5EA_SIG_KILOMETRAGE_JDD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_ESM_KILOMETRAGE_JDD_Mx02},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_ESM_5EA_SIG_CODES_DEFAUT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_ESM_CODES_DEFAUT_Mx01},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_ESM_5EA_SIG_SITUATION_VIE_JDD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_ESM_SITUATION_VIE_JDD_Mx02},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_ESM_5EA_SIG_REFERENCE_HORAIRE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_ESM_REFERENCE_HORAIRE_Mx01},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_EMIS_NEW_JDD_AVAS_5F1_SIG_NOMBRE_TRAMES, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_EMIS_NEW_JDD_AVAS_NOMBRE_TRAMES_Mx},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_EMIS_NEW_JDD_AVAS_5F1_SIG_NUMERO_TRAME, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_EMIS_NEW_JDD_AVAS_NUMERO_TRAME_Mx01},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_EMIS_NEW_JDD_AVAS_5F1_SIG_ETAT_DTC, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_EMIS_NEW_JDD_AVAS_ETAT_DTC_Mx},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_EMIS_NEW_JDD_AVAS_5F1_SIG_TYPE_MESSAGE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_EMIS_NEW_JDD_AVAS_TYPE_MESSAGE_Mx},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_EMIS_NEW_JDD_AVAS_5F1_SIG_KILOMETRAGE_JDD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_EMIS_NEW_JDD_AVAS_KILOMETRAGE_JDD_Mx02},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_EMIS_NEW_JDD_AVAS_5F1_SIG_CODES_DEFAUT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_EMIS_NEW_JDD_AVAS_CODES_DEFAUT_Mx01},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_EMIS_NEW_JDD_AVAS_5F1_SIG_SITUATION_VIE_JDD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_EMIS_NEW_JDD_AVAS_SITUATION_VIE_JDD_Mx02},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_EMIS_NEW_JDD_AVAS_5F1_SIG_REFERENCE_HORAIRE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_EMIS_NEW_JDD_AVAS_REFERENCE_HORAIRE_Mx01},
			//{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_REP_DIAG_BSI_SIG_DATA_DIAG_RES_BCM,C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DATA_DIAG_RES_BCM},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_CMM_768_SIG_NOMBRE_TRAMES, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_CMM_NOMBRE_TRAMES_Mx},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_CMM_768_SIG_NUMERO_TRAME, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_CMM_NUMERO_TRAME_Mx01},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_CMM_768_SIG_ETAT_DTC, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_CMM_ETAT_DTC_Mx},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_CMM_768_SIG_TYPE_MESSAGE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_CMM_TYPE_MESSAGE_Mx},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_CMM_768_SIG_KILOMETRAGE_JDD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_CMM_KILOMETRAGE_JDD_Mx02},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_CMM_768_SIG_CODES_DEFAUT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_CMM_CODES_DEFAUT_Mx01},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_CMM_768_SIG_SITUATION_VIE_JDD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_CMM_SITUATION_VIE_JDD_Mx02},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_CMM_768_SIG_REFERENCE_HORAIRE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_CMM_REFERENCE_HORAIRE_Mx01},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_BV_769_SIG_NOMBRE_TRAMES, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_BV_NOMBRE_TRAMES_Mx},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_BV_769_SIG_NUMERO_TRAME, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_BV_NUMERO_TRAME_Mx01},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_BV_769_SIG_ETAT_DTC, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_BV_ETAT_DTC_Mx},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_BV_769_SIG_TYPE_MESSAGE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_BV_TYPE_MESSAGE_Mx},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_BV_769_SIG_KILOMETRAGE_JDD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_BV_KILOMETRAGE_JDD_Mx02},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_BV_769_SIG_CODES_DEFAUT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_BV_CODES_DEFAUT_Mx01},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_BV_769_SIG_SITUATION_VIE_JDD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_CMM_NUMERO_TRAME_Mx01},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_BV_769_SIG_REFERENCE_HORAIRE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_BV_REFERENCE_HORAIRE_Mx01},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_NEW_JDD_DIRA_775_SIG_NOMBRE_TRAMES, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_NEW_JDD_DIRA_NOMBRE_TRAMES_Mx},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_NEW_JDD_DIRA_775_SIG_NUMERO_TRAME, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_NEW_JDD_DIRA_NUMERO_TRAME_Mx01},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_NEW_JDD_DIRA_775_SIG_ETAT_DTC, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_NEW_JDD_DIRA_ETAT_DTC_Mx},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_NEW_JDD_DIRA_775_SIG_TYPE_MESSAGE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_NEW_JDD_DIRA_TYPE_MESSAGE_Mx},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_NEW_JDD_DIRA_775_SIG_KILOMETRAGE_JDD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_NEW_JDD_DIRA_KILOMETRAGE_JDD_Mx02},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_NEW_JDD_DIRA_775_SIG_CODES_DEFAUT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_NEW_JDD_DIRA_CODES_DEFAUT_Mx01},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_NEW_JDD_DIRA_775_SIG_SITUATION_VIE_JDD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_NEW_JDD_DIRA_SITUATION_VIE_JDD_Mx02},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_NEW_JDD_DIRA_775_SIG_REFERENCE_HORAIRE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_NEW_JDD_DIRA_REFERENCE_HORAIRE_Mx01},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_LVNSD_77A_SIG_NOMBRE_TRAMES, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_LVNSD_NOMBRE_TRAMES_Mx},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_LVNSD_77A_SIG_NUMERO_TRAME, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_LVNSD_NUMERO_TRAME_Mx01},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_LVNSD_77A_SIG_ETAT_DTC, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_LVNSD_ETAT_DTC_Mx},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_LVNSD_77A_SIG_TYPE_MESSAGE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_LVNSD_TYPE_MESSAGE_Mx},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_LVNSD_77A_SIG_KILOMETRAGE_JDD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_LVNSD_KILOMETRAGE_JDD_Mx02},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_LVNSD_77A_SIG_CODES_DEFAUT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_LVNSD_CODES_DEFAUT_Mx01},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_LVNSD_77A_SIG_SITUATION_VIE_JDD, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_LVNSD_SITUATION_VIE_JDD_Mx02},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_EMIS_NEW_JDD_LVNSD_77A_SIG_REFERENCE_HORAIRE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_HS3_EMIS_NEW_JDD_LVNSD_REFERENCE_HORAIRE_Mx01},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_ETAT_INFO_CRASH_19_SIG_CRASH_MAX_DELTA_VX, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_CRASH_MAX_DELTA_VX_oETAT_INFO_CRASH_19},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_ETAT_INFO_CRASH_19_SIG_CRASH_MAX_DELTA_VY, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_CRASH_MAX_DELTA_VY_oETAT_INFO_CRASH_19},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_ETAT_INFO_CRASH_19_SIG_CRASH_MAX_DELTA_V_RANGE, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_CRASH_MAX_DELTA_V_RANGE_oETAT_INFO_CRASH_19},
			//{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_REQ_DIAG_BSRF_SIG_DATA_DIAG_REQ_BSRF,C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_NUMBER},
			//{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_IS_DIAG_UDS_ON_CAN_7FFh_SIG_DATA_DIAG_REQ_7FFh,C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_DATA_DIAG_REQ_7FFh},
			{NetworkManager::NetworkTypes::NTW_RXSGN_Key::NTW_RX_MSG_HS3_REMOTE_ACTION_STATUS_SIG_IMMO_EVENT, C_COMMONAPI_SERVER_NetworkAPI_IMP::rawCanSinal::NTW_RX_SIGNAL_IMMO_EVENT}};
	return MCU_to_TCU_RX_SIGNAL_MAP[RX_key];
}

C_COMMONAPI_CLIENT_IMP::iviCanDatasend C_COMMONAPI_CLIENT_IMP::TX_Signal_Mapping(NetworkManager::NetworkTypes::NTW_TXSGN_Key TX_key)
{
    ClassLog(DLT_LOG_VERBOSE) << "TX_Signal_Mapping : TX_key " << TX_key << C_DLT_LOG::endl;
    
    static const std::map<NetworkManager::NetworkTypes::NTW_TXSGN_Key, C_COMMONAPI_CLIENT_IMP::iviCanDatasend>
    MCU_to_TCU_TX_SIGNAL_MAP = {
        
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_CLIM_REM_2_11B_SIG_DMD_MENU_CLIM_PREC_ON_REM_3, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_ON_REM_3 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_CLIM_REM_2_11B_SIG_DMD_MENU_CLIM_PREC_LU_REM_3, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_LU_REM_3 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_CLIM_REM_2_11B_SIG_DMD_MENU_CLIM_PREC_MA_REM_3, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_MA_REM_3 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_CLIM_REM_2_11B_SIG_DMD_MENU_CLIM_PREC_ME_REM_3, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_ME_REM_3 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_CLIM_REM_2_11B_SIG_DMD_MENU_CLIM_PREC_JE_REM_3, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_JE_REM_3 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_CLIM_REM_2_11B_SIG_DMD_MENU_CLIM_PREC_VE_REM_3, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_VE_REM_3 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_CLIM_REM_2_11B_SIG_DMD_MENU_CLIM_PREC_SA_REM_3, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_SA_REM_3 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_CLIM_REM_2_11B_SIG_DMD_MENU_CLIM_PREC_DI_REM_3, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_DI_REM_3 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_CLIM_REM_2_11B_SIG_DMD_MENU_CLIM_PREC_H_REM_3,  iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_H_REM_3 },

        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_CLIM_REM_2_11B_SIG_DMD_MENU_CLIM_PREC_ON_REM_4, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_ON_REM_4 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_CLIM_REM_2_11B_SIG_DMD_MENU_CLIM_PREC_LU_REM_4, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_LU_REM_4 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_CLIM_REM_2_11B_SIG_DMD_MENU_CLIM_PREC_MA_REM_4, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_MA_REM_4 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_CLIM_REM_2_11B_SIG_DMD_MENU_CLIM_PREC_ME_REM_4, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_ME_REM_4 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_CLIM_REM_2_11B_SIG_DMD_MENU_CLIM_PREC_JE_REM_4, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_JE_REM_4 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_CLIM_REM_2_11B_SIG_DMD_MENU_CLIM_PREC_VE_REM_4, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_VE_REM_4 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_CLIM_REM_2_11B_SIG_DMD_MENU_CLIM_PREC_SA_REM_4, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_SA_REM_4 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_CLIM_REM_2_11B_SIG_DMD_MENU_CLIM_PREC_DI_REM_4, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_DI_REM_4 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_CLIM_REM_2_11B_SIG_DMD_MENU_CLIM_PREC_H_REM_4,  iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_H_REM_4 },

        // --- Profiles / BSRF / Privacy ---
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PROFILS_SIG_ACCUEIL_COND, iviCanDatasend::NTW_TX_SIGNAL_ACCUEIL_COND },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_BSRF_MASCOM_UPD_SEC_CLK_SIG_UPD_SEC_CLK_SEC_REQ, iviCanDatasend::NTW_TX_SIGNAL_UPD_SEC_CLK_SEC_REQ },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_BSRF_MASCOM_UPD_SEC_CLK_SIG_UPD_SEC_CLK_MIN_REQ, iviCanDatasend::NTW_TX_SIGNAL_UPD_SEC_CLK_MIN_REQ },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_BSRF_MASCOM_UPD_SEC_CLK_SIG_UPD_SEC_CLK_HR_REQ,  iviCanDatasend::NTW_TX_SIGNAL_UPD_SEC_CLK_HR_REQ },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_BSRF_MASCOM_UPD_SEC_CLK_SIG_UPD_SEC_CLK_DAY_REQ, iviCanDatasend::NTW_TX_SIGNAL_UPD_SEC_CLK_DAY_REQ },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_BSRF_MASCOM_UPD_SEC_CLK_SIG_UPD_SEC_CLK_MTH_REQ, iviCanDatasend::NTW_TX_SIGNAL_UPD_SEC_CLK_MTH_REQ },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_BSRF_MASCOM_UPD_SEC_CLK_SIG_UPD_SEC_CLK_YR_REQ,  iviCanDatasend::NTW_TX_SIGNAL_UPD_SEC_CLK_YR_REQ },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PROFILS_2_SIG_DMD_MENU_PRIVACY_MODE,  iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_PRIVACY_MODE },

        // --- Remote actions (Gen1 / Gen2) ---
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_REMOTE_ACTION_REQ_254_SIG_REMOTE_IMMO_PWD,        iviCanDatasend::NTW_TX_SIGNAL_REMOTE_IMMO_PWD },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_REMOTE_ACTION_REQ_254_SIG_REMOTE_IMMO_REQ,        iviCanDatasend::NTW_TX_SIGNAL_REMOTE_IMMO_REQ },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_REMOTE_ACTION_REQ_254_SIG_REMOTE_TURN_LIGHTS_REQ, iviCanDatasend::NTW_TX_REMOTE_TURN_LIGHTS_REQ },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_REMOTE_ACTION_REQ_254_SIG_REMOTE_HORN_REQUEST,    iviCanDatasend::NTW_TX_SIGNAL_REMOTE_HORN_REQUEST },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_REMOTE_ACTION_REQ_254_SIG_REMOTE_LOCK_UNLOCK_REQ, iviCanDatasend::NTW_TX_SIGNAL_REMOTE_ACTION_REQ_254__REMOTE_LOCK_UNLOCK_REQ },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_REMOTE_ACTION_REQ_2_394_SIG_RQ_LOCK_UNLOCK_REM_GEN2, iviCanDatasend::NTW_TX_SIGNAL_RQ_LOCK_UNLOCK_REM_GEN2 },

        // --- SIVI ---
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_SIVI_347_SIG_CHIME_MUTE_REQ, iviCanDatasend::NTW_TX_SIGNAL_CHIME_MUTE_REQ },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_SIVI_347_SIG_Update_Req,     iviCanDatasend::NTW_TX_SIGNAL_Update_Req },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_SIVI_STATUS_2_SIG_NEXT_CHARG_STATION_MAXPOWER,    iviCanDatasend::NTW_TX_SIGNAL_NEXT_CHARG_STATION_MAXPOWER },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_SIVI_STATUS_2_SIG_NEXT_CHARG_STATION_DISTANCE,    iviCanDatasend::NTW_TX_SIGNAL_NEXT_CHARG_STATION_DISTANCE },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_SIVI_STATUS_2_SIG_NEXT_CHARG_STATION_TIMETOTRAVEL, iviCanDatasend::NTW_TX_SIGNAL_NEXT_CHARG_STATION_TIMETOTRAVEL },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_SIVI_STATUS_2_SIG_NEXT_CHARG_STATION_ARRIVALSOC,   iviCanDatasend::NTW_TX_SIGNAL_NEXT_CHARG_STATION_ARRIVALSOC },

        // --- GNSS EXT CLOCK ---
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_GNSS_EXT_CLOCK_SIG_EXTGPSCLKYR,   iviCanDatasend::NTW_TX_SIGNAL_EXTGPSCLKYR },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_GNSS_EXT_CLOCK_SIG_EXTGPSCLKSEC1, iviCanDatasend::NTW_TX_SIGNAL_EXTGPSCLKSEC1 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_GNSS_EXT_CLOCK_SIG_EXTGPSCLKMTH,  iviCanDatasend::NTW_TX_SIGNAL_EXTGPSCLKMTH },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_GNSS_EXT_CLOCK_SIG_EXTGPSCLKMINS, iviCanDatasend::NTW_TX_SIGNAL_EXTGPSCLKMINS },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_GNSS_EXT_CLOCK_SIG_EXTGPSCLKHR,   iviCanDatasend::NTW_TX_SIGNAL_EXTGPSCLKHR },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_GNSS_EXT_CLOCK_SIG_EXTGPSCLKDAY,  iviCanDatasend::NTW_TX_SIGNAL_EXTGPSCLKDAY },

        // --- CLIM REM 31B (specifics) ---
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_CLIM_REM_31B_SIG_DISPO_DMD_PRECOND_REM, iviCanDatasend::NTW_TX_SIGNAL_DISPO_DMD_PRECOND_REM },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_CLIM_REM_31B_SIG_DMD_MENU_CLIM_PREC_ASAP, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_ASAP },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_CLIM_REM_31B_SIG_DMD_MENU_CLIM_PREC_ON_REM_1, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_ON_REM_1 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_CLIM_REM_31B_SIG_DMD_MENU_CLIM_PREC_LU_REM_1, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_LU_REM_1 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_CLIM_REM_31B_SIG_DMD_MENU_CLIM_PREC_MA_REM_1, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_MA_REM_1 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_CLIM_REM_31B_SIG_DMD_MENU_CLIM_PREC_ME_REM_1, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_ME_REM_1 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_CLIM_REM_31B_SIG_DMD_MENU_CLIM_PREC_JE_REM_1, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_JE_REM_1 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_CLIM_REM_31B_SIG_DMD_MENU_CLIM_PREC_VE_REM_1, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_VE_REM_1 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_CLIM_REM_31B_SIG_DMD_MENU_CLIM_PREC_SA_REM_1, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_SA_REM_1 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_CLIM_REM_31B_SIG_DMD_MENU_CLIM_PREC_DI_REM_1, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_DI_REM_1 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_CLIM_REM_31B_SIG_DMD_MENU_CLIM_PREC_H_REM_1,  iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_H_REM_1 },

        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_CLIM_REM_31B_SIG_DMD_MENU_CLIM_PREC_ON_REM_2, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_ON_REM_2 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_CLIM_REM_31B_SIG_DMD_MENU_CLIM_PREC_LU_REM_2, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_LU_REM_2 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_CLIM_REM_31B_SIG_DMD_MENU_CLIM_PREC_MA_REM_2, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_MA_REM_2 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_CLIM_REM_31B_SIG_DMD_MENU_CLIM_PREC_ME_REM_2, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_ME_REM_2 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_CLIM_REM_31B_SIG_DMD_MENU_CLIM_PREC_JE_REM_2, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_JE_REM_2 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_CLIM_REM_31B_SIG_DMD_MENU_CLIM_PREC_VE_REM_2, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_VE_REM_2 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_CLIM_REM_31B_SIG_DMD_MENU_CLIM_PREC_SA_REM_2, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_SA_REM_2 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_CLIM_REM_31B_SIG_DMD_MENU_CLIM_PREC_DI_REM_2, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_DI_REM_2 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_CLIM_REM_31B_SIG_DMD_MENU_CLIM_PREC_H_REM_2,  iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_H_REM_2 },

        // --- HS3_ECRAN_INFO_PRG_CLIM (specifics; placeholders removed) ---
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PRG_CLIM_SIG_DISPO_DMD_PRECOND,       iviCanDatasend::NTW_TX_SIGNAL_DISPO_DMD_PRECOND },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PRG_CLIM_SIG_DMD_MENU_CLIM_PREC_DI_1, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_DI_1 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PRG_CLIM_SIG_DMD_MENU_CLIM_PREC_DI_2, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_DI_2 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PRG_CLIM_SIG_DMD_MENU_CLIM_PREC_H_1,  iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_H_1 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PRG_CLIM_SIG_DMD_MENU_CLIM_PREC_H_2,  iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_H_2 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PRG_CLIM_SIG_DMD_MENU_CLIM_PREC_JE_1, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_JE_1 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PRG_CLIM_SIG_DMD_MENU_CLIM_PREC_JE_2, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_JE_2 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PRG_CLIM_SIG_DMD_MENU_CLIM_PREC_LU_1, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_LU_1 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PRG_CLIM_SIG_DMD_MENU_CLIM_PREC_LU_2, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_LU_2 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PRG_CLIM_SIG_DMD_MENU_CLIM_PREC_MA_1, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_MA_1 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PRG_CLIM_SIG_DMD_MENU_CLIM_PREC_MA_2, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_MA_2 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PRG_CLIM_SIG_DMD_MENU_CLIM_PREC_ME_1, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_ME_1 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PRG_CLIM_SIG_DMD_MENU_CLIM_PREC_ME_2, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_ME_2 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PRG_CLIM_SIG_DMD_MENU_CLIM_PREC_ON_1, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_ON_1 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PRG_CLIM_SIG_DMD_MENU_CLIM_PREC_ON_2, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_ON_2 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PRG_CLIM_SIG_DMD_MENU_CLIM_PREC_SA_1, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_SA_1 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PRG_CLIM_SIG_DMD_MENU_CLIM_PREC_SA_2, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_SA_2 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PRG_CLIM_SIG_DMD_MENU_CLIM_PREC_VE_1, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_VE_1 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PRG_CLIM_SIG_DMD_MENU_CLIM_PREC_VE_2, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_VE_2 },

        // --- CLIM_2 (fix: second H_3 was actually H_4) ---
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PRG_CLIM_2_SIG_DMD_MENU_CLIM_PREC_DI_3, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_DI_3 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PRG_CLIM_2_SIG_DMD_MENU_CLIM_PREC_DI_4, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_DI_4 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PRG_CLIM_2_SIG_DMD_MENU_CLIM_PREC_H_3,  iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_H_3 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PRG_CLIM_2_SIG_DMD_MENU_CLIM_PREC_H_4,  iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_H_4 }, // fixed
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PRG_CLIM_2_SIG_DMD_MENU_CLIM_PREC_JE_3, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_JE_3 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PRG_CLIM_2_SIG_DMD_MENU_CLIM_PREC_JE_4, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_JE_4 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PRG_CLIM_2_SIG_DMD_MENU_CLIM_PREC_LU_3, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_LU_3 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PRG_CLIM_2_SIG_DMD_MENU_CLIM_PREC_LU_4, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_LU_4 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PRG_CLIM_2_SIG_DMD_MENU_CLIM_PREC_MA_3, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_MA_3 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PRG_CLIM_2_SIG_DMD_MENU_CLIM_PREC_MA_4, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_MA_4 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PRG_CLIM_2_SIG_DMD_MENU_CLIM_PREC_ME_3, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_ME_3 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PRG_CLIM_2_SIG_DMD_MENU_CLIM_PREC_ME_4, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_ME_4 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PRG_CLIM_2_SIG_DMD_MENU_CLIM_PREC_ON_3, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_ON_3 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PRG_CLIM_2_SIG_DMD_MENU_CLIM_PREC_ON_4, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_ON_4 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PRG_CLIM_2_SIG_DMD_MENU_CLIM_PREC_SA_3, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_SA_3 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PRG_CLIM_2_SIG_DMD_MENU_CLIM_PREC_SA_4, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_SA_4 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PRG_CLIM_2_SIG_DMD_MENU_CLIM_PREC_VE_3, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_VE_3 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_ECRAN_INFO_PRG_CLIM_2_SIG_DMD_MENU_CLIM_PREC_VE_4, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_CLIM_PREC_VE_4 },

        // --- GSM EXT CLOCK (specifics; placeholders removed) ---
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_GSM_EXT_CLOCK_SIG_GSMEXTCLKDAY,  iviCanDatasend::NTW_TX_SIGNAL_GSMEXTCLKDAY },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_GSM_EXT_CLOCK_SIG_GSMEXTCLKHR,   iviCanDatasend::NTW_TX_SIGNAL_GSMEXTCLKHR },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_GSM_EXT_CLOCK_SIG_GSMEXTCLKMINS, iviCanDatasend::NTW_TX_SIGNAL_GSMEXTCLKMINS },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_GSM_EXT_CLOCK_SIG_GSMEXTCLKMTH,  iviCanDatasend::NTW_TX_SIGNAL_GSMEXTCLKMTH },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_GSM_EXT_CLOCK_SIG_GSMEXTCLKSEC1, iviCanDatasend::NTW_TX_SIGNAL_GSMEXTCLKSEC1 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS3_GSM_EXT_CLOCK_SIG_GSMEXTCLKYR,   iviCanDatasend::NTW_TX_SIGNAL_GSMEXTCLKYR },

        // --- RTAB (specifics; placeholders removed for non-REM) ---
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_RTAB_REM_35B_SIG_DISPO_DMD_RECHARGE_REM,      iviCanDatasend::NTW_TX_SIGNAL_DISPO_DMD_RECHARGE_REM },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_RTAB_REM_35B_SIG_DMD_MENU_RTAB_TYPE_RECH_REM, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_RTAB_TYPE_RECH_REM },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_RTAB_REM_35B_SIG_DMD_MENU_RTAB_REC_H_DEB_REM, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_RTAB_REC_H_DEB_REM },

        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_RTAB_SIG_DISPO_DMD_RECHARGE, iviCanDatasend::NTW_TX_SIGNAL_DISPO_DMD_RECHARGE },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_RTAB_SIG_DMD_MENU_RTAB_REC_H_DEB, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_RTAB_REC_H_DEB },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ECRAN_INFO_PRG_RTAB_SIG_DMD_MENU_RTAB_TYPE_RECH, iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_RTAB_TYPE_RECH },

        // --- HS7 date/time ---
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS7_DMD_MAJ_DATE_HEURE_SIG_MODE_HEURE_CLIENT, iviCanDatasend::NTW_TX_SIGNAL_MODE_HEURE_CLIENT_HS7 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS7_DMD_MAJ_DATE_HEURE_SIG_ANNEE_HORLOGE,     iviCanDatasend::NTW_TX_SIGNAL_ANNEE_HORLOGE_HS7 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS7_DMD_MAJ_DATE_HEURE_SIG_MOIS_HORLOGE,      iviCanDatasend::NTW_TX_SIGNAL_MOIS_HORLOGE_HS7 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS7_DMD_MAJ_DATE_HEURE_SIG_JOUR_HORLOGE,      iviCanDatasend::NTW_TX_SIGNAL_JOUR_HORLOGE_HS7 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS7_DMD_MAJ_DATE_HEURE_SIG_HEURE_HORLOGE,     iviCanDatasend::NTW_TX_SIGNAL_HEURE_HORLOGE_HS7 },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_HS7_DMD_MAJ_DATE_HEURE_SIG_MINUTE_HORLOGE,    iviCanDatasend::NTW_TX_SIGNAL_MINUTE_HORLOGE_HS7 },

        // --- ETAT_MDS / REVEIL / IVI language ---
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ETAT_MDS_3A9_SIG_CS_PARAM_VHL_MOBILITY,        iviCanDatasend::NTW_TX_SIGNAL_CS_PARAM_VHL_MOBILITY },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ETAT_MDS_3A9_SIG_DMD_MENU_PRIVACY_MODE_REM,    iviCanDatasend::NTW_TX_SIGNAL_DMD_MENU_PRIVACY_MODE_REM },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ETAT_MDS_3A9_SIG_DMD_MUTE_SUAL,                 iviCanDatasend::NTW_TX_SIGNAL_DMD_MUTE_SUAL },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_ETAT_MDS_3A9_SIG_XCALL_STATUS,                  iviCanDatasend::NTW_TX_SIGNAL_XCALL_STATUS },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_REVEIL_MDS_43C_SIG_REV,                        iviCanDatasend::NTW_TX_SIGNAL_REV },
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_SC_INFOTAIN_SIVI_364h_SIG_IVI_Language_SELECTION, iviCanDatasend::NTW_TX_SIGNAL_IVI_Language_SELECTION },

        // --- INFO NAV 3 (keep specific; earlier placeholder removed) ---
        { NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_INFO_NAV_3_SIG_FUSEAU_HORAIRE, iviCanDatasend::NTW_TX_SIGNAL_FUSEAU_HORAIRE },
    };

    const auto it = MCU_to_TCU_TX_SIGNAL_MAP.find(TX_key);
    if (it == MCU_to_TCU_TX_SIGNAL_MAP.end()) {
        // As requested: if there is no explicit mapping, still map to NTW_TX_SIGNAL_NUMBER
        ClassLog(DLT_LOG_WARN) << "TX_Signal_Mapping: No explicit mapping for TX_key " << TX_key
                               << " -> using NTW_TX_SIGNAL_NUMBER" << C_DLT_LOG::endl;
        return iviCanDatasend::NTW_TX_SIGNAL_NUMBER;
    }
    return it->second;
}


C_COMMONAPI_CLIENT_IMP::calib_num C_COMMONAPI_CLIENT_IMP::Tx_ConvertCAPItoMCU(NetworkManager::NetworkTypes::NTW_TXSGN_Key TX_key)
{
	ClassLog(DLT_LOG_VERBOSE) << "Tx_ConvertCAPItoMCU : TX_key " << TX_key << C_DLT_LOG::endl;
	std::map<NetworkManager::NetworkTypes::NTW_TXSGN_Key, C_COMMONAPI_CLIENT_IMP::calib_num> map_capi_mcu =
	{
		{NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_DEMANDES_BSRF_SIG_SLI_CS_SPEED_LIMIT, C_COMMONAPI_CLIENT_IMP::calib_num::Genric_TX_SIGNAL_SLI_CS_SPEED_LIMIT},
		{NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_DEMANDES_BSRF_SIG_SLI_CS_ROAD_TYPE, C_COMMONAPI_CLIENT_IMP::calib_num::Genric_TX_SIGNAL_SLI_CS_ROAD_TYPE},
		{NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_DEMANDES_BSRF_SIG_SLI_CS_COUNTRY_CODE, C_COMMONAPI_CLIENT_IMP::calib_num::Genric_TX_SIGNAL_SLI_CS_COUNTRY_CODE},
		{NetworkManager::NetworkTypes::NTW_TXSGN_Key::NTW_TX_MSG_DEMANDES_BSRF_SIG_SLI_CS_CONFIDENCE_LEVEL, C_COMMONAPI_CLIENT_IMP::calib_num::Genric_TX_SIGNAL_SLI_CS_CONFIDENCE_LEVEL}
	};
	auto it = map_capi_mcu.find(TX_key);
	if (it == map_capi_mcu.end()) 
	{
		ClassLog(DLT_LOG_VERBOSE) << "Tx_ConvertCAPItoMCU : Invalid TX_key " << TX_key << C_DLT_LOG::endl;
    	return C_COMMONAPI_CLIENT_IMP::calib_num::Genric_TX_SIGNAL_NUMBER;
	}
	return map_capi_mcu[TX_key];
}
