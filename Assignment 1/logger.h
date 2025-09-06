/*********************************************************************************
 * Name:        Mohit Solanki
 * Email:       msolanki9@myseneca.ca
 * Student ID:  131874232
 * Date:        06/06/2025
 *
 *I declare that this submission is the result of my own work and I only copied the code that my professor provided           
 to complete my assignments. This submitted piece of work has not been shared with any other student or 3rd party            
 ontent provider.
 *********************************************************************************/

#ifndef SENECA_LOGGER_H
#define SENECA_LOGGER_H

#include <iostream>
#include "event.h"

namespace seneca {

    class Logger {
        Event* m_events{ nullptr };
        size_t m_size{ 0 };
        size_t m_capacity{ 0 };

        void resize();


    public:
        Logger();
        ~Logger();


        Logger(Logger&& src) noexcept;
        Logger& operator=(Logger&& src) noexcept;


        Logger(const Logger&) = delete;
        Logger& operator=(const Logger&) = delete;


        void addEvent(const Event& event);


        friend std::ostream& operator<<(std::ostream& os, const Logger& log);
    };

}
#endif // SENECA_LOGGER_H
