#pragma once

#include <string>
#include <vector>
#include <stdexcept>

#ifndef HEADER_H
#define HEADER_H

std::vector<std::string> lexer(std::vector<std::string>);

std::vector<std::string> assembler(std::vector<std::vector<std::string>>);


std::vector<std::vector<std::string>> compilerL1(std::vector<std::string>, std::string&);


inline void check_instruction_size(const std::vector<std::string>& instruction)
{
	if (instruction.empty())
	{
		throw std::invalid_argument("命令が空です。");
	}
	const auto& op = instruction[0];
	std::size_t required = 3;
	if ("add" == op || "nand" == op || "sub" == op || "mul" == op || "div" == op || "mod" == op)
	{
		required = 4;
	}
	else if ("label" == op || "jump" == op)
	{
		required = 2;
	}
	else if ("halt" == op || "dummy" == op)
	{
		required = 1;
	}
	if (instruction.size() < required)
	{
		throw std::invalid_argument("オペランドが不足しています。対象の命令は " + op + " です。");
	}
}

std::vector<std::string> assemblerL1(std::vector<std::vector<std::string>>);

std::vector<std::vector<std::string>> assemblerL2(std::vector<std::vector<std::vector<std::string>>>);

std::vector<std::vector<std::vector<std::string>>> assemblerL3(std::vector<std::vector<std::string>>);

std::vector<std::string> msa3_to_CREDJXXXVII(std::vector<std::string>);


// stringがintに変換可能ならtrueを返す
bool string_to_int_check(std::string);

// 0~15を0~Fに変換する
std::string four_bit_DEC_to_HEX(std::string);

#endif