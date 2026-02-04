#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
	stack: local variables
	heap: malloc
	Data & BSS Segments: static and global variables


	Statik değişkenler,
		ilk değerlerini alıp almadıklarına göre iki alt bölüme ayrılır:

	Initialized Data Segment: Eğer değişkenine bir başlangıç değeri verdiysen (static int x = 5;),
		bu değer burada saklanır.

	BSS (Block Started by Symbol): Eğer değişkenine değer vermediysen (static int x;),
		program başladığında otomatik olarak 0 (veya NULL) değeri atanır ve bu bölümde saklanır.

	Neden Silinmiyorlar?
	Normal değişkenler fonksiyon bittiğinde Stack Pointer'ın hareket etmesiyle "geçersiz" hale gelir. Ancak Data/BSS segmentleri,
		programın başlangıcından bitişine kadar RAM'de sabit bir adreste tutulur. get_next_line fonksiyonun bittiğinde,
		işlemci Stack'teki yerel değişkenleri unutur ama Data segmentindeki statik değişkenin adresini ve içindeki veriyi asla unutmaz
	char *p = malloc() --> p(stack) *p(heap)
*/

void	normal_degisken_testi(void)
{
	int	sayi;

	sayi = 0;
	sayi++;
	printf("[Normal] Sayi degeri: %d (Her seferinde sifirlaniyor)\n", sayi);
}

void	static_degisken_testi(void)
{
	static int	gizli_hafiza = 0;

	gizli_hafiza++;
	printf("[Static] Gizli Hafiza: %d (Artarak devam ediyor!)\n", gizli_hafiza);
}

int	main(void)
{
	printf("=== TEST 1: NORMAL vs STATIC ===\n");
	normal_degisken_testi();
	normal_degisken_testi();
	normal_degisken_testi();

	printf("\n-----------------------------\n\n");

	static_degisken_testi();
	static_degisken_testi();
	static_degisken_testi();

	return (0);
}
