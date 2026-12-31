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
		throw std::invalid_argument("Empty instruction");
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
		throw std::invalid_argument("Missing operand for " + op);
	}
}

std::vector<std::string> assemblerL1(std::vector<std::vector<std::string>>);

std::vector<std::vector<std::string>> assemblerL2(std::vector<std::vector<std::vector<std::string>>>);

std::vector<std::vector<std::vector<std::string>>> assemblerL3(std::vector<std::vector<std::string>>);

std::vector<std::string> msa3_to_CREDJXXXVII(std::vector<std::string>);


// string‚ªint‚É•ÏŠ·‰Â”\‚È‚çtrue‚ð•Ô‚·
bool string_to_int_check(std::string);

// 0~15‚ð0~F‚É•ÏŠ·‚·‚é
std::string four_bit_DEC_to_HEX(std::string);

#endif