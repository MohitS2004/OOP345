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


#ifndef SENECA_DICTIONARY_H
#define SENECA_DICTIONARY_H

#include <string>
#include "settings.h"

namespace seneca {

    enum class PartOfSpeech {
        Unknown,
        Noun,
        Pronoun,
        Adjective,
        Adverb,
        Verb,
        Preposition,
        Conjunction,
        Interjection,
    };


    struct Word {
        std::string m_word;
        std::string m_definition;
        PartOfSpeech m_pos = PartOfSpeech::Unknown;
    };


    class Dictionary {
        Word* m_words{ nullptr };
        size_t m_size{ 0 };
        void copyFrom(const Dictionary& src);


    public:
        Dictionary();
        Dictionary(const char* filename);
        Dictionary(const Dictionary& src);
        Dictionary(Dictionary&& src) noexcept;
        Dictionary& operator=(const Dictionary& src);
        Dictionary& operator=(Dictionary&& src) noexcept;
        ~Dictionary();

        void searchWord(const char* word) const;


    };


    const char* toString(PartOfSpeech pos);

}

#endif // SENECA_DICTIONARY_H
