// アセンブリL2をアセンブリL1に変換するcppファイルです
// 命令とレジスタの配置を受け取り、ラベル以外を機械語にほぼ1対1で対応するアセンブリに変換します
// 出力はそのままassemblerL1.cppに送れるような形になっています
// レジスタ15番地はレジスタ管理のメモリアクセス用に用意されています

#include <string>
#include <vector>
#include <array>
#include <algorithm>
#include <iterator>

#include "Header.h"

#include <iostream>

std::vector<std::vector<std::string>> assemblerL2(std::vector<std::vector<std::vector<std::string>>> assemblyL2)
{
	// assemblyL2[][0]は命令、assemblyL2[][1]は実行前のレジスタ、assemblyL2[][2]は実行後のレジスタ
	// 厳密には実行前のレジスタは命令の実行準備前のレジスタ、実行後のレジスタは命令の実行準備としてメモリアクセスを行った後のレジスタ

	// 変換後のassemblyL1を入れる
	std::vector<std::vector<std::string>> complete_assemblyL1 = {};

	// 変数番号-1はゼロレジスタを意味するので全てのレジスタの配列の先頭に-1を追加する
	for (int i = 0; i < assemblyL2.size(); i++)
	{
		assemblyL2[i][1].insert(assemblyL2[i][1].begin(), "-1");
		assemblyL2[i][2].insert(assemblyL2[i][2].begin(), "-1");
	}

	// 変数番号が変化した場合は変数番号をメモリアドレスとしてメモリにアクセスしてレジスタの中身を書き換える
	
	for (int i = 0; i < assemblyL2.size(); i++)
	{
		// labelにジャンプした後メモリ読み出しが行われるようにするためにラベルだけここで追加する
		if ("label" == assemblyL2[i][0][0])
		{
			complete_assemblyL1.push_back(assemblyL2[i][0]);
		}

		for (int j = 0; j < assemblyL2[i][1].size(); j++)
		{
			if (assemblyL2[i][1][j] != assemblyL2[i][2][j])
			{
				if ("" != assemblyL2[i][1][j])
				{
					complete_assemblyL1.push_back({ "imm", "15", assemblyL2[i][1][j] });
					complete_assemblyL1.push_back({ "mem_store", "15", std::to_string(j) });
				}
				if ("" != assemblyL2[i][2][j])
				{
					complete_assemblyL1.push_back({ "imm", "15", assemblyL2[i][2][j] });
					complete_assemblyL1.push_back({ "mem_load", std::to_string(j), "15" });
				}
			}
		}

		// 命令の変数をレジスタのアドレスに変換しながらcomplete_assemblyL1に追加していく

		if ("add" == assemblyL2[i][0][0])
		{
			auto ope0 = std::find(assemblyL2[i][2].begin(), assemblyL2[i][2].end(), assemblyL2[i][0][1]);
			auto ope1 = std::find(assemblyL2[i][2].begin(), assemblyL2[i][2].end(), assemblyL2[i][0][2]);
			auto ope2 = std::find(assemblyL2[i][2].begin(), assemblyL2[i][2].end(), assemblyL2[i][0][3]);
			complete_assemblyL1.push_back({
				"add",
				std::to_string(std::distance(assemblyL2[i][2].begin(), ope0)),
				std::to_string(std::distance(assemblyL2[i][2].begin(), ope1)),
				std::to_string(std::distance(assemblyL2[i][2].begin(), ope2)),
			});
		}
		else if ("sub" == assemblyL2[i][0][0])
		{
			auto ope0 = std::find(assemblyL2[i][2].begin(), assemblyL2[i][2].end(), assemblyL2[i][0][1]);
			auto ope1 = std::find(assemblyL2[i][2].begin(), assemblyL2[i][2].end(), assemblyL2[i][0][2]);
			auto ope2 = std::find(assemblyL2[i][2].begin(), assemblyL2[i][2].end(), assemblyL2[i][0][3]);
			complete_assemblyL1.push_back({
				"sub",
				std::to_string(std::distance(assemblyL2[i][2].begin(), ope0)),
				std::to_string(std::distance(assemblyL2[i][2].begin(), ope1)),
				std::to_string(std::distance(assemblyL2[i][2].begin(), ope2)),
			});
		}
		else if ("mul" == assemblyL2[i][0][0])
		{
			auto ope0 = std::find(assemblyL2[i][2].begin(), assemblyL2[i][2].end(), assemblyL2[i][0][1]);
			auto ope1 = std::find(assemblyL2[i][2].begin(), assemblyL2[i][2].end(), assemblyL2[i][0][2]);
			auto ope2 = std::find(assemblyL2[i][2].begin(), assemblyL2[i][2].end(), assemblyL2[i][0][3]);
			complete_assemblyL1.push_back({
				"mul",
				std::to_string(std::distance(assemblyL2[i][2].begin(), ope0)),
				std::to_string(std::distance(assemblyL2[i][2].begin(), ope1)),
				std::to_string(std::distance(assemblyL2[i][2].begin(), ope2)),
			});
		}
		else if ("div" == assemblyL2[i][0][0])
		{
			auto ope0 = std::find(assemblyL2[i][2].begin(), assemblyL2[i][2].end(), assemblyL2[i][0][1]);
			auto ope1 = std::find(assemblyL2[i][2].begin(), assemblyL2[i][2].end(), assemblyL2[i][0][2]);
			auto ope2 = std::find(assemblyL2[i][2].begin(), assemblyL2[i][2].end(), assemblyL2[i][0][3]);
			complete_assemblyL1.push_back({
				"div",
				std::to_string(std::distance(assemblyL2[i][2].begin(), ope0)),
				std::to_string(std::distance(assemblyL2[i][2].begin(), ope1)),
				std::to_string(std::distance(assemblyL2[i][2].begin(), ope2)),
			});
		}
		else if ("mod" == assemblyL2[i][0][0])
		{
			auto ope0 = std::find(assemblyL2[i][2].begin(), assemblyL2[i][2].end(), assemblyL2[i][0][1]);
			auto ope1 = std::find(assemblyL2[i][2].begin(), assemblyL2[i][2].end(), assemblyL2[i][0][2]);
			auto ope2 = std::find(assemblyL2[i][2].begin(), assemblyL2[i][2].end(), assemblyL2[i][0][3]);
			complete_assemblyL1.push_back({
				"mod",
				std::to_string(std::distance(assemblyL2[i][2].begin(), ope0)),
				std::to_string(std::distance(assemblyL2[i][2].begin(), ope1)),
				std::to_string(std::distance(assemblyL2[i][2].begin(), ope2)),
			});
		}
		else if ("nand" == assemblyL2[i][0][0])
		{
			auto ope0 = std::find(assemblyL2[i][2].begin(), assemblyL2[i][2].end(), assemblyL2[i][0][1]);
			auto ope1 = std::find(assemblyL2[i][2].begin(), assemblyL2[i][2].end(), assemblyL2[i][0][2]);
			auto ope2 = std::find(assemblyL2[i][2].begin(), assemblyL2[i][2].end(), assemblyL2[i][0][3]);
			complete_assemblyL1.push_back({
				"nand",
				std::to_string(std::distance(assemblyL2[i][2].begin(), ope0)),
				std::to_string(std::distance(assemblyL2[i][2].begin(), ope1)),
				std::to_string(std::distance(assemblyL2[i][2].begin(), ope2)),
				});
		}
		else if ("inc" == assemblyL2[i][0][0])
		{
			auto ope0 = std::find(assemblyL2[i][2].begin(), assemblyL2[i][2].end(), assemblyL2[i][0][1]);
			auto ope1 = std::find(assemblyL2[i][2].begin(), assemblyL2[i][2].end(), assemblyL2[i][0][2]);
			complete_assemblyL1.push_back({
				"inc",
				std::to_string(std::distance(assemblyL2[i][2].begin(), ope0)),
				std::to_string(std::distance(assemblyL2[i][2].begin(), ope1)),
			});
		}
		else if ("dec" == assemblyL2[i][0][0])
		{
			auto ope0 = std::find(assemblyL2[i][2].begin(), assemblyL2[i][2].end(), assemblyL2[i][0][1]);
			auto ope1 = std::find(assemblyL2[i][2].begin(), assemblyL2[i][2].end(), assemblyL2[i][0][2]);
			complete_assemblyL1.push_back({
				"dec",
				std::to_string(std::distance(assemblyL2[i][2].begin(), ope0)),
				std::to_string(std::distance(assemblyL2[i][2].begin(), ope1)),
			});
		}
		else if ("imm" == assemblyL2[i][0][0])
		{
			auto ope0 = std::find(assemblyL2[i][2].begin(), assemblyL2[i][2].end(), assemblyL2[i][0][1]);
			complete_assemblyL1.push_back({
				"imm",
				std::to_string(std::distance(assemblyL2[i][2].begin(), ope0)),
				assemblyL2[i][0][2],
			});
		}
		else if ("mem_load" == assemblyL2[i][0][0])
		{
			auto ope0 = std::find(assemblyL2[i][2].begin(), assemblyL2[i][2].end(), assemblyL2[i][0][1]);
			complete_assemblyL1.push_back({
				"mem_load",
				std::to_string(std::distance(assemblyL2[i][2].begin(), ope0)),
				assemblyL2[i][0][2],
			});
		}
		else if ("mem_store" == assemblyL2[i][0][0])
		{
			auto ope0 = std::find(assemblyL2[i][2].begin(), assemblyL2[i][2].end(), assemblyL2[i][0][2]);
			complete_assemblyL1.push_back({
				"mem_store",
				assemblyL2[i][0][1],
				std::to_string(std::distance(assemblyL2[i][2].begin(), ope0)),
			});
		}
		else if ("sto_load" == assemblyL2[i][0][0])
		{
			auto ope0 = std::find(assemblyL2[i][2].begin(), assemblyL2[i][2].end(), assemblyL2[i][0][2]);
			complete_assemblyL1.push_back({
				"sto_load",
				assemblyL2[i][0][1],
				std::to_string(std::distance(assemblyL2[i][2].begin(), ope0)),
			});
		}
		else if ("sto_store" == assemblyL2[i][0][0])
		{
			auto ope0 = std::find(assemblyL2[i][2].begin(), assemblyL2[i][2].end(), assemblyL2[i][0][1]);
			complete_assemblyL1.push_back({
				"sto_store",
				std::to_string(std::distance(assemblyL2[i][2].begin(), ope0)),
				assemblyL2[i][0][2],
			});
		}
		else if ("input" == assemblyL2[i][0][0])
		{
			auto ope0 = std::find(assemblyL2[i][2].begin(), assemblyL2[i][2].end(), assemblyL2[i][0][1]);
			complete_assemblyL1.push_back({
				"input",
				std::to_string(std::distance(assemblyL2[i][2].begin(), ope0)),
				assemblyL2[i][0][2],
			});
		}
		else if ("output" == assemblyL2[i][0][0])
		{
			auto ope0 = std::find(assemblyL2[i][2].begin(), assemblyL2[i][2].end(), assemblyL2[i][0][2]);
			complete_assemblyL1.push_back({
				"output",
				assemblyL2[i][0][1],
				std::to_string(std::distance(assemblyL2[i][2].begin(), ope0)),
			});
		}
		else if ("dummy" == assemblyL2[i][0][0])
		{
			continue;
		}
		else if ("label" != assemblyL2[i][0][0])
		{
			complete_assemblyL1.push_back(assemblyL2[i][0]);
		}
	}

	/*	ジャンプ系の命令の場合は
		ジャンプアドレス用即値命令(ここで追加)
		条件用演算命令
		ジャンプ命令
		の順番になるようにして、途中でレジスタ管理のメモリアクセスなどが発生しないようにする*/

	for (int i = 0; i < complete_assemblyL1.size(); i++)
	{
		if ("if" == complete_assemblyL1[i][0])
		{
			// 条件用演算命令を入れる
			std::vector<std::string> calculation_inst = {};
			// 条件用演算命令を探しに行く
			for (int j = i - 1; j >= 0; j -= 2)
			{
				if ("mem_store" == complete_assemblyL1[j][0])
				{
					continue;
				}
				else
				{
					calculation_inst = complete_assemblyL1[j];
					complete_assemblyL1.erase(complete_assemblyL1.begin() + j);
					break;
				}
			}
			// 条件用演算命令をジャンプ命令の1つ前に配置しなおす
			complete_assemblyL1.insert(complete_assemblyL1.begin() + i - 1, calculation_inst);
			// ジャンプアドレス用即値命令を条件用演算命令の1つ前に追加する
			complete_assemblyL1.insert(complete_assemblyL1.begin() + i - 1, {"imm", "15", "0"});
			// 命令を追加した分iを調整する
			i += 1;
		}
		else if ("jump" == complete_assemblyL1[i][0])
		{
			// ジャンプアドレス用即値命令をjumpの1つ前に追加する
			complete_assemblyL1.insert(complete_assemblyL1.begin() + i, { "imm", "15", "0" });
			// 命令を追加した分iを調整する
			i += 1;
		}
	}


	std::cout << "ここからcomplete_assemblyL1の中身\n";
	for (int i = 0; i < complete_assemblyL1.size(); i++)
	{
		for (int j = 0; j < complete_assemblyL1[i].size(); j++)
		{
			std::cout << complete_assemblyL1[i][j] << " ";
		}
		std::cout << "\n";
	}
	std::cout << "\n";

	return complete_assemblyL1;
}