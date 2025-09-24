#include <stdlib.h>
#include <unistd.h>
#include <poll.h>
#include <thread>
#include "C_APP_IMP.h"
#include "LegatoServer.h"
#include <chrono>
#include <thread>

int main(int argc, char *argv[]) {
	C_APP_IMP* l_app = C_APP_IMP::Instance();
	std::this_thread::sleep_for(std::chrono::seconds(10));
	if (NULL != l_app) {
		if (nre::NreErr::OK == l_app->Open()) {
			LE_DEBUG("Network nre loop");
			l_app->Run();
		}
	}

	return (0);
}

