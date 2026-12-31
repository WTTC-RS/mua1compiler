#pragma once

#include <string>
#include <vector>

#ifndef HEADER_H
#define HEADER_H

std::vector<std::string> lexer(std::vector<std::string>);

std::vector<std::string> assembler(std::vector<std::vector<std::string>>);


std::vector<std::vector<std::string>> compilerL1(std::vector<std::string>, std::string&);


std::vector<std::string> assemblerL1(std::vector<std::vector<std::string>>);

std::vector<std::vector<std::string>> assemblerL2(std::vector<std::vector<std::vector<std::string>>>);

std::vector<std::vector<std::vector<std::string>>> assemblerL3(std::vector<std::vector<std::string>>);

std::vector<std::string> msa3_to_CREDJXXXVII(std::vector<std::string>);


// string‚ªint‚É•ÏŠ·‰Â”\‚È‚çtrue‚ð•Ô‚·
bool string_to_int_check(std::string);

// 0~15‚ð0~F‚É•ÏŠ·‚·‚é
std::string four_bit_DEC_to_HEX(std::string);

#endif