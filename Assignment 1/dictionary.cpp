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



#include "dictionary.h"
#include <fstream>
#include <iostream>
#include <vector>
#include <iomanip>
#include <utility>

namespace seneca {

    PartOfSpeech parsePOS(const std::string& token) {
        if (token == "n." || token == "n. pl.") return PartOfSpeech::Noun;
        else if (token == "adv.") return PartOfSpeech::Adverb;
        else if (token == "a.") return PartOfSpeech::Adjective;
        else if (token == "v." || token == "v. i." || token == "v. t." || token == "v. t. & i.") return PartOfSpeech::Verb;
        else if (token == "prep.") return PartOfSpeech::Preposition;
        else if (token == "pron.") return PartOfSpeech::Pronoun;
        else if (token == "conj.") return PartOfSpeech::Conjunction;
        else if (token == "interj.") return PartOfSpeech::Interjection;
        else return PartOfSpeech::Unknown;
    }


    const char* toString(PartOfSpeech pos) {
        switch (pos) {
        case PartOfSpeech::Noun: return "noun";
        case PartOfSpeech::Pronoun: return "pronoun";
        case PartOfSpeech::Adjective: return "adjective";
        case PartOfSpeech::Adverb: return "adverb";
        case PartOfSpeech::Verb: return "verb";
        case PartOfSpeech::Preposition: return "preposition";
        case PartOfSpeech::Conjunction: return "conjunction";
        case PartOfSpeech::Interjection: return "interjection";
        default: return "";
        }
    }


    Dictionary::Dictionary() : m_words(nullptr), m_size(0) {}

    Dictionary::Dictionary(const char* filename) : m_words(nullptr), m_size(0) {
        if (!filename || filename[0] == '\0') {
            std::cerr << "Error: No filename provided.\n";
            return;
        }


        std::ifstream file(filename);
        if (!file) {
            std::cerr << "Error: Cannot open file: " << filename << "\n";
            return;
        }


        std::vector<Word> words;
        std::string line;


        while (std::getline(file, line)) {
            size_t pos1 = line.find(',');
            size_t pos2 = line.find(',', pos1 + 1);


            if (pos1 != std::string::npos && pos2 != std::string::npos) {
                Word w;
                w.m_word = line.substr(0, pos1);
                std::string posStr = line.substr(pos1 + 1, pos2 - pos1 - 1);
                w.m_definition = line.substr(pos2 + 1);
                w.m_pos = parsePOS(posStr);
                words.push_back(w);
            }
        }


        m_size = words.size();
        m_words = new Word[m_size];
        for (size_t i = 0; i < m_size; ++i) {
            m_words[i] = words[i];
        }
    }


    void Dictionary::copyFrom(const Dictionary& src) {
        m_size = src.m_size;
        m_words = new Word[m_size];
        for (size_t i = 0; i < m_size; ++i) {
            m_words[i] = src.m_words[i];
        }
    }


    Dictionary::Dictionary(const Dictionary& src) : m_words(nullptr), m_size(0) {
        copyFrom(src);
    }


    Dictionary& Dictionary::operator=(const Dictionary& src) {
        if (this != &src) {
            delete[] m_words;
            copyFrom(src);
        }
        return *this;
    }



    Dictionary::Dictionary(Dictionary&& src) noexcept
        : m_words(std::exchange(src.m_words, nullptr)),
        m_size(std::exchange(src.m_size, 0)) {}


    Dictionary& Dictionary::operator=(Dictionary&& src) noexcept {
        if (this != &src) {
            delete[] m_words;
            m_words = std::exchange(src.m_words, nullptr);
            m_size = std::exchange(src.m_size, 0);
        }
        return *this;
    }


    Dictionary::~Dictionary() {
        delete[] m_words;
        m_words = nullptr;
        m_size = 0;
    }


    void Dictionary::searchWord(const char* word) const {
        if (!m_words || m_size == 0 || !word || std::string(word).empty()) {
            std::cout << "Word '" << word << "' was not found in the dictionary." << std::endl;
            return;
        }


        bool found = false;
        size_t wordLength = 0;


        for (size_t i = 0; i < m_size; ++i) {
            if (m_words[i].m_word == word) {
                if (!found) {
                   
                    std::cout << m_words[i].m_word;

                    std::cout << " -"; 

                    if (g_settings.m_verbose && m_words[i].m_pos != PartOfSpeech::Unknown)
                        std::cout << " (" << toString(m_words[i].m_pos) << ")";

                    std::cout << " " << m_words[i].m_definition << std::endl;

                    wordLength = m_words[i].m_word.length();
                    found = true;
                }


                else {
                   
                    std::cout << std::string(wordLength, ' ') << " -";

                    if (g_settings.m_verbose && m_words[i].m_pos != PartOfSpeech::Unknown)
                        std::cout << " (" << toString(m_words[i].m_pos) << ")";

                    std::cout << " " << m_words[i].m_definition << std::endl;
                }


                if (!g_settings.m_show_all)
                    break;
            }
        }


        if (!found) {
            std::cout << "Word '" << word << "' was not found in the dictionary." << std::endl;
        }
    }


}
