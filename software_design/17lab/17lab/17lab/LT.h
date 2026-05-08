#pragma once
#define LEXEMA_FIXSIZE 1	// Ôèêñèðîâàííûé ðàçìåð ëåêñåìû
#define LT_MAXSIZE 4096		// Ìàêñèìàëüíûé ðàçìåð òàáëèöû ëåêñåì
#define LT_TI_NULLIDX 0xffffffff	// Íåò çàïèñè â òàáëèöå èäåíòèôèêàòîðîâ
#define LEX_INTEGER		't'	// Ëåêñåìà äëÿ öåëûõ ÷èñåë
#define LEX_STRING		't'	// Ëåêñåìà äëÿ ñòðîê
#define LEX_LITERAL		'l'	// Ëåêñåìà äëÿ ëèòåðàëîâ
#define LEX_ID			'i'	// Ëåêñåìà äëÿ èäåíòèôèêàòîðîâ
#define LEX_FUNCTION	'f'	// Ëåêñåìà äëÿ ôóíêöèé
#define LEX_MAINFUNC	'm'	// Ëåêñåìà äëÿ ãëàâíîé ôóíêöèè
#define LEX_DECLARE		'd'	// Ëåêñåìà äëÿ îáúÿâëåíèé
#define LEX_RETURN		'r'	// Êëþ÷åâîå ñëîâî return
#define LEX_PRINT		'p'	// Êëþ÷åâîå ñëîâî print
#define LEX_SEMICOLON	';'	// ;
#define LEX_COMMA		','	// ,
#define LEX_LEFTBRACE	'{'	// {
#define LEX_RIGHTBRACE	'}'	// }
#define LEX_LEFTHESIS	'('	// (
#define LEX_RIGHTHESIS	')'	// )
#define LEX_PLUS		'v'	// +
#define LEX_MINUS		'v'	// -
#define LEX_STAR		'v'	// *
#define LEX_DIRSLASH	'v'	// /
#define LEX_RAV			'='	// =
#define LIB_FUNCTION1 "substr"
#define LIB_FUNCTION2 "strlen"


namespace LT	// Ïðîñòðàíñòâî èìåí äëÿ òàáëèöû ëåêñåì
{
	struct Entry	// Ñòðóêòóðà äëÿ ïðåäñòàâëåíèÿ çàïèñè â òàáëèöå ëåêñåì
	{
		unsigned char lexema;	/// Ëåêñåìà
		int sn;			/// Íîìåð ñòðîêè â èñõîäíîì êîäå
		int idxTI;		/// Èíäåêñ â òàáëèöå èäåíòèôèêàòîðîâ èëè LT_TI_NULLIDX
		std::string comm{};
	};

	struct LexTable		// Ñòðóêòóðà äëÿ òàáëèöû ëåêñåì
	{
		int maxsize;	/// Ìàêñèìàëüíûé ðàçìåð òàáëèöû < LT_MAXSIZE
		int size;		/// Òåêóùèé ðàçìåð òàáëèöû < maxsize
		Entry* table;	/// Ìàññèâ çàïèñåé òàáëèöû ëåêñåì
	};

	LexTable Create( // Ñîçäàòü òàáëèöó ëåêñåì
		int size	/// Ðàçìåð òàáëèöû ëåêñåì < LT_MAXSIZE
	);
	void Add(				// Äîáàâèòü çàïèñü â òàáëèöó ëåêñåì
		LexTable& lextable, /// Ññûëêà íà òàáëèöó ëåêñåì
		Entry entry			/// Çàïèñü äëÿ äîáàâëåíèÿ
	);

	Entry GetEntry(			// Ïîëó÷èòü çàïèñü èç òàáëèöû ëåêñåì ïî èíäåêñó
		LexTable& lextable,	/// Ññûëêà íà òàáëèöó ëåêñåì
		int n				/// Èíäåêñ çàïèñè
	);

	void Delete(LexTable& lextable); // Óäàëèòü òàáëèöó ëåêñåì (îñâîáîäèòü ïàìÿòü)
};