#include<fstream>
#include <iostream>
#include<vector>
#include<string>
#include<iterator>
#include<algorithm>
#include<deque>
#include <iterator>
#include<map>// TIP To <b>Run</b> code, press <shortcut actionId="Run"/> or click the <icon src="AllIcons.Actions.Execute"/> icon in the gutter.
#include<string_view>

#include "LogParser.h"

int main() {
    LogParser parser;
    std::ifstream logDosyasi("log.txt");
    std::string satir;
    std::map<std::string, int> errorLogs;

    if (!logDosyasi.is_open()) {
        std::cerr << "Error opening log file" << std::endl;
        return 1;
    }

    std::istream_iterator<std::string> okuyucu(logDosyasi);
    std::istream_iterator<std::string> dosya_sonu;

    while (okuyucu != dosya_sonu) {
        std::string kelime=*okuyucu;

        if (kelime=="time out"||kelime=="denied") {
            errorLogs[kelime]++;
        }
        ++okuyucu;
    }
    logDosyasi.close();
    std::cout<<"------Hata Frekans Raporu------"<<"\n";
    for (const auto& it: errorLogs) {
        std::cout<<it.first<<"Hatasından"<<it.second<<"tane var."<<"\n";
    }
    return 0;
}
