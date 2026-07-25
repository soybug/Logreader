//
// Created by HP on 23.07.2026.
//
#include <iostream>
#include <vector>
#include <algorithm>
#include <sstream>
#include <fstream>
#include<string_view>

#include "LogParser.h"

bool LogParser::loadFromFile(const std::string& filepath) {
    std::ifstream file(filepath,std::ios::in | std::ios::binary);
    if (!file) {
        std::cerr << "Could not open file=> " << filepath << std::endl;
        return false;
    }
    file.seekg(0,std::ios::end);
    std::streampos size = file.tellg();
    file.seekg(0,std::ios::beg);

    m_rawData.resize(size);

    if (file.read(&m_rawData[0],size)) {
        parseLines();
        return true;
    }
    return false;
}
const std::vector<std::string_view>& LogParser::getLines() const {
    return m_logLines;
}
void LogParser::parseLines() {
    std::string_view dataView(m_rawData);

    size_t start=0;
    size_t end=dataView.find('\n');

    while (end!=std::string_view::npos) {
        m_logLines.emplace_back(dataView.substr(start,end-start));
        start=end+1;
        end=dataView.find('\n',start);
    }
    if (start<dataView.size()) {
        m_logLines.emplace_back(dataView.substr(start));
    }
}
std::vector<std::string_view> LogParser::filterLogs(std::string_view keyword) const {
    std::vector<std::string_view> filteredLines;

    std::ranges::copy_if(m_logLines,std::back_inserter(filteredLines),
        [keyword](std::string_view line) {
            return line.find(keyword)!=std::string_view::npos;
        });
    return filteredLines;
}