#include <iostream>
#include <windows.h>
#include <intrin.h>
#include <string>
#include <sstream>
#include <iomanip>
#include <iphlpapi.h>
#include <thread>
#include <chrono>
#pragma comment(lib, "iphlpapi.lib")


std::string getMAC() {
    IP_ADAPTER_INFO AdapterInfo[16];
    DWORD dwBufLen = sizeof(AdapterInfo);
    if (GetAdaptersInfo(AdapterInfo, &dwBufLen) != ERROR_SUCCESS)
        return "00:00:00:00:00:00";

    PIP_ADAPTER_INFO pAdapterInfo = AdapterInfo;
    std::ostringstream mac;
    for (UINT i = 0; i < pAdapterInfo->AddressLength; i++) {
        if (i != 0) mac << ":";
        mac << std::hex << std::setw(2) << std::setfill('0') << (int)pAdapterInfo->Address[i];
    }
    return mac.str();
}


std::string getCPU() {
    int cpuInfo[4] = { 0, 0, 0, 0 };
    __cpuid(cpuInfo, 0);

    std::ostringstream oss;
    for (int i = 0; i < 4; i++) {
        oss << std::hex << std::setw(8) << std::setfill('0') << cpuInfo[i];
    }
    return oss.str();
}


std::string getHWID() {
    return getCPU() + "-" + getMAC();
}


void banner() {
    std::cout << R"(  
  __  __ ___ _   _ ___     _    ____  ______ _____ 
 |  \/  |_ _| \ | |_ _|   / \  |  _ \|  ____| ____|
 | |\/| || ||  \| || |   / _ \ | | | | |__  |  _|  
 | |  | || || |\  || |  / ___ \| |_| |  __| | |___ 
 |_|  |_|___|_| \_|___|/_/   \_\____/|_|    |_____|
                                                  
           Developed by Igr0t
)" << std::endl;
}

int main() {
    banner();

    std::string mac = getMAC();
    std::string hwid = getHWID();

    std::cout << "\nMAC Address: " << mac << std::endl;
    std::cout << "HWID: " << hwid << std::endl;

    std::this_thread::sleep_for(std::chrono::seconds(20));

    return 0;
}
