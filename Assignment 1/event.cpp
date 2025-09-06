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


#include <iostream>
#include <iomanip>
#include <utility>
#include <chrono>
#include "event.h"
#include "settings.h"


namespace seneca {


    Event::Event() = default;


    Event::Event(const char* name, const std::chrono::nanoseconds& duration)
        : m_name(name ? name : ""), m_duration(duration) {
    }


    std::ostream& operator<<(std::ostream& out, const Event& event) {
        static int counter = 1;


        out << std::setw(2) << std::right << counter++ << ": "
            << std::setw(40) << std::right << event.m_name << " -> ";


        std::string unit = g_settings.m_time_units;
        long long value = 0;
        int width = 0;
        std::string label;


        if (unit == "seconds") {
            value = std::chrono::duration_cast<std::chrono::seconds>(event.m_duration).count();
            width = 2;
            label = " seconds";
        }


        else if (unit == "milliseconds") {
            value = std::chrono::duration_cast<std::chrono::milliseconds>(event.m_duration).count();
            width = 5;
            label = " milliseconds";
        }


        else if (unit == "microseconds") {
            value = std::chrono::duration_cast<std::chrono::microseconds>(event.m_duration).count();
            width = 8;
            label = " microseconds";
        }


        else {
            value = std::chrono::duration_cast<std::chrono::nanoseconds>(event.m_duration).count();
            width = 11;
            label = " nanoseconds";
        }


        out << std::setw(width) << value << label;
        return out;
    }


}
