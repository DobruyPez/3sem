#pragma once
#include "Log.h"
#include "IT.h"
#include "LT.h"	

using namespace std;
namespace PN {
	LT::LexTable PolishNotation(int lextable_pos, LT::LexTable& lextable, IT::IdTable& idtable);
	void showPolishNotation(LT::LexTable lextable, Log::LOG& log);
}