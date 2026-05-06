// $Id: kvii_gen.cc,v 1.2 2003/08/01 19:11:36 andete Exp $

#include <cstdio>
#include <iostream>

main()
{
	FILE* f = fopen("kvii_092A0_09DDF.dump", "r");
	signed char buffer[32];

	int teller = 0;

	unsigned int count = 0x092A0;
	while (!feof(f))
	{
		fread(buffer, 1, 32, f);
		teller++;
		std::cout <<
"	{\n" <<
"		\"" << "King's Valley II " << std::hex << count << std::dec << "\",\n" <<
"		{\n";

		count += 32;
		for (int i=0; i <32; i++)
		{
			std::cout << (signed int)buffer[i] << ",";
		}
		std::cout << "\n";

		std::cout <<
"		}\n" <<
"	},\n";
	}
	std::cerr << teller << "\n";
}
