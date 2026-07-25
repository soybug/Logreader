//
// Created by HP on 23.07.2026.
//

#ifndef UNTITLED_LOGPARSER_H
#define UNTITLED_LOGPARSER_H
#include<iostream>
#include<string>
#include<string_view>
#include<vector>

class LogParser
{
private:
    // Tüm dosya içeriğini tek bir blok halinde tutacağımız ana bellek alanı.
    std::string m_rawData;

    // m_rawData üzerindeki metinlere işaret eden hafif pencereler.
    std::vector<std::string_view> m_logLines;

public:
    // Varsayılan yapıcı (constructor) ve yıkıcı (destructor)
    LogParser() = default;
    ~LogParser() = default;

    // Dosyayı belleğe yükleme fonksiyonu
    bool loadFile(const std::string& filepath);

    bool loadFromFile(const std::string &filepath);

    // İşlenmiş satırları döndüren fonksiyon
    const std::vector<std::string_view>& getLines() const;
    std::vector<std::string_view> filterLogs(std::string_view keyword) const;

private:
    // Bellekteki veriyi string_view'lara parçalayan yardımcı fonksiyon
    void parseLines();
};


#endif //UNTITLED_LOGPARSER_H