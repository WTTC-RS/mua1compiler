// mua1Compiler.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
// mua1言語で書かれたプログラムをCREDJXXXVII向けの樽生成mcfunctionに変換します

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <filesystem>
#include <array>
#include <sstream>
#include <stdexcept>

#include <windows.h>
#include <commdlg.h>

#include "Header.h"

// CSVファイル読み込み
bool readCode(std::vector<std::string>& data)
{
    wchar_t filename[MAX_PATH] = L"";

    OPENFILENAMEW dialog{};
    dialog.lStructSize = sizeof(dialog);
    dialog.lpstrFile = filename;
    dialog.nMaxFile = MAX_PATH;
    dialog.lpstrFilter = L"txtファイル (*.txt)\0*.txt\0";
    dialog.Flags = OFN_FILEMUSTEXIST;

    // ファイル選択
    if (!GetOpenFileNameW(&dialog))
    {
        if (CommDlgExtendedError() != 0)
        {
            throw std::runtime_error("File selection failed");
        }
        return false;
    }

    // ファイルを開く
    std::ifstream file;
    file.open(filename);

    if (!file.is_open())
    {
        throw std::runtime_error("Cannot open input file");
    }

    std::string line;

    while (std::getline(file, line))
    {
        data.push_back(line);
    }

    if (file.bad() || !file.eof())
    {
        throw std::runtime_error("Cannot read input file");
    }
    return true;
}

// エラーログ書き込み
void writeERROR(const std::string error_mes)
{
    std::ofstream file("error_log.txt");

    file << error_mes << std::endl;

    file.close();
}

// CSVファイル書き込み
void writeCSV(const std::vector<std::string>& data)
{
    wchar_t filename[MAX_PATH] = L"msa3_program.csv";

    OPENFILENAMEW dialog{};
    dialog.lStructSize = sizeof(dialog);
    dialog.lpstrFile = filename;
    dialog.nMaxFile = MAX_PATH;
    dialog.lpstrFilter = L"CSVファイル (*.csv)\0*.csv\0";
    dialog.lpstrDefExt = L"csv";
    dialog.Flags = OFN_PATHMUSTEXIST | OFN_OVERWRITEPROMPT;

    // 保存先選択
    if (!GetSaveFileNameW(&dialog))
    {
        return;
    }

    // ファイルを開く
    std::ofstream file;
    file.open(filename);

    if (!file.is_open())
    {
        std::cout << "保存エラー\n";
        return;
    }

    for (const auto& line : data)
    {
        file << line << '\n';
    }
}


int main() try
{
    // エラーメッセージを入れる
    std::string error_mes = "エラーはありません";

    // エラーメッセージが更新されていたらエラー内容を出力する
    const std::string default_error_mes = error_mes;

    // mua1ソースコード読み込み
    std::vector<std::string> input_data;
    if (!readCode(input_data))
    {
        return 0;
    }

    // 字句解析を行った後のコード
    std::vector<std::string> lexer_ed = lexer(input_data);

    std::vector<std::vector<std::string>> assemblyL3 = compilerL1(lexer_ed, error_mes);

    writeERROR(error_mes);

    if (default_error_mes != error_mes)
    {
        std::cout << "エラーが発生しました\n";
        std::cout << "エラー内容 : " + error_mes + "\n";

        return 1;
    }

    std::vector<std::vector<std::vector<std::string>>> assemblyL2 = assemblerL3(assemblyL3);

    std::vector<std::vector<std::string>> assemblyL1 = assemblerL2(assemblyL2);

    // アセンブリL1からmsa3(16進数)に変換後のコード
    std::vector<std::string> msa3 = assemblerL1(assemblyL1);

    // msa3をCREDJXXXVIIのROMの形に合うように変換する
    std::vector<std::string> CREDJXXXVII_program = msa3_to_CREDJXXXVII(msa3);

    writeCSV(CREDJXXXVII_program);

    return 0;
}
catch (const std::exception& e)
{
    writeERROR(e.what());
    std::cerr << e.what() << "\n";
    return 1;
}