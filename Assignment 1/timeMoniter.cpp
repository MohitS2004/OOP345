
/*********************************************************************************
 * Name:        Mohit Solanki
 * Email:       msolanki9@myseneca.ca
 * Student ID:  131874232
 * Date:        06/06/2025
 *
 *I declare that this submission is the result of my own work and I only copied the code that my professor provided
 to complete my assignments. This submitted piece of work has not been shared with any other student or 3rd party    
 content provider.
 *********************************************************************************/
#include "timeMonitor.h"
#include "event.h"
#include <chrono>

namespace seneca {


    void TimeMonitor::startEvent(const char* name) {
        m_name = (name != nullptr) ? name : "Error: No Name";
        m_timeStart = std::chrono::steady_clock::now();
    }


    Event TimeMonitor::stopEvent() {
        auto timeEnd = std::chrono::steady_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(timeEnd - m_timeStart);
        return Event(m_name.c_str(), duration);
    }


}
