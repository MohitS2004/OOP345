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

#ifndef SENECA_TIMEMONITOR_H
#define SENECA_TIMEMONITOR_H

#include <chrono>
#include <string>
#include "event.h"

namespace seneca {

    class TimeMonitor {
        std::string m_name{};
        std::chrono::steady_clock::time_point m_timeStart{};

    public:

        void startEvent(const char* name);


        Event stopEvent();
    };

}

#endif // SENECA_TIMEMONITOR_H
