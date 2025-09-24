#include "C_APP_IMP.h"

C_APP_IMP* C_APP_IMP::m_instance = NULL;

C_APP_IMP::C_APP_IMP() :
		C_APP_GEN(), m_ctrl() {

}

C_APP_IMP::~C_APP_IMP() {

}

C_APP_IMP* C_APP_IMP::Instance() {
	if (NULL == m_instance) {
		m_instance = new (std::nothrow) C_APP_IMP;
		if (NULL != m_instance) {

		}
	}
	return m_instance;
}

std::error_code C_APP_IMP::Init() {
	m_ctrl.init();
	return nre::NreErr::OK;
}

void C_APP_IMP::SignalHandler(struct signalfd_siginfo & p_signalfd_siginfo) {
	ClassLog(DLT_LOG_INFO) << "C_APP_IMP Signal "
			<< p_signalfd_siginfo.ssi_signo << " received !" << C_DLT_LOG::endl;
	return;
}

