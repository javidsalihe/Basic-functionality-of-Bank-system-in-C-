//
// Created by Javid Salihe on 21.03.25.
//

#ifndef FILEMANAGER_H
#define FILEMANAGER_H
#include <iostream>
#include <fstream>

class FileManager {
    private:
    std::string m_file_name;
    public:
    FileManager();
    FileManager(std::string file_name);
    ~FileManager() {}
    std::string getFileName() const;
    void setFileName(std::string file_name);

    bool FileExists() const;
    template <typename T>
    bool readData(std::vector<T>& data) const {
        std::ifstream infile(m_file_name);
        if (!infile) {
            std::cout << "Fehler: Datei konnte nicht geöffnet werden!" << std::endl;
            return false;
        }
        T item;
        while (infile >> item) {
            data.push_back(item);
        }
        infile.close();
        return true;
    }
    bool writeData(const std::string& data) const;

};


#endif //FILEMANAGER_H
