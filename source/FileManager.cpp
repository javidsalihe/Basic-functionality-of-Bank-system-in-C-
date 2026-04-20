//
// Created by Javid Salihe on 21.03.25.
//
#include "../header/FileManager.h"

FileManager::FileManager() : m_file_name("") {}
FileManager::FileManager(std::string file_name) : m_file_name(file_name) {}
std::string FileManager::getFileName()const {
    return m_file_name;
}
void FileManager::setFileName(std::string file_name){
    m_file_name = file_name;
}

bool FileManager::FileExists() const {
    std::ifstream infile(m_file_name);
    return infile.is_open();
}

// Methode zum Schreiben von Daten in die Datei
bool FileManager::writeData(const std::string& data) const {
    std::ofstream outfile(m_file_name, std::ios::app);  // Öffnen im Anhängmodus
    if (!outfile) {
        std::cout << "Fehler: Datei konnte nicht geöffnet werden!" << std::endl;
        return false;
    }

    outfile << data << std::endl;
    outfile.close();
    return true;
}

