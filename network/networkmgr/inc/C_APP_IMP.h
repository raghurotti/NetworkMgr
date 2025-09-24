#include "C_APP_GEN.h"
#include "C_CONTROLLER_IMP.h"
#include <sys/signalfd.h>

class C_APP_IMP: public nre::C_APP_GEN {
public:
	static C_APP_IMP* Instance(void);

	~C_APP_IMP();

protected:
	C_APP_IMP();

	std::error_code Init(void);

private:
	C_CONTROLLER_IMP m_ctrl;

	static C_APP_IMP* m_instance;

	virtual void SignalHandler(struct signalfd_siginfo&);

};
