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

#include "logger.h"

namespace seneca {

    Logger::Logger()
        : m_events(nullptr), m_size(0), m_capacity(0) {}


    Logger::~Logger() {
        delete[] m_events;
    }


    Logger::Logger(Logger&& src) noexcept
        : m_events(src.m_events), m_size(src.m_size), m_capacity(src.m_capacity) {
        src.m_events = nullptr;
        src.m_size = 0;
        src.m_capacity = 0;
    }


    Logger& Logger::operator=(Logger&& src) noexcept {
        if (this != &src) {
            delete[] m_events;

            m_events = src.m_events;
            m_size = src.m_size;
            m_capacity = src.m_capacity;

            src.m_events = nullptr;
            src.m_size = 0;
            src.m_capacity = 0;
        }

        return *this;
    }

    void Logger::resize() {
        size_t newCapacity = (m_capacity == 0) ? 2 : m_capacity * 2;
        Event* newArray = new Event[newCapacity];

        for (size_t i = 0; i < m_size; ++i) {
            newArray[i] = m_events[i];
        }


        delete[] m_events;
        m_events = newArray;
        m_capacity = newCapacity;
    }


    void Logger::addEvent(const Event& event) {
        if (m_size == m_capacity) {
            resize();
        }

        m_events[m_size++] = event;
    }


    std::ostream& operator<<(std::ostream& out, const Logger& log) {
        for (size_t i = 0; i < log.m_size; ++i) {
            out << log.m_events[i] << '\n';
        }
        return out;
    }

}
