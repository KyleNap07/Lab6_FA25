/*
- Kyle Napier
- Computer Science FA25
- 12-2-2025
- Write a program that reads characters representing
binary base 2 number frome a file and translates 
them into decimal base 10 numbers.
*/

#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>

static std::string centerNums(const std::string& s, int width)
{
	int length = static_cast<int>(s.length());
	if (length >= width)
		return s;
	int pad = width - length;
	int left = pad / 2;
	int right = pad - left;
	return std::string(left, ' ') + s + std::string(right, ' ');
}

int main()
{
	std::ifstream infile("BinaryIn.dat");
	if (!infile)
	{
		std::cerr << "Error: couldnt open file" << std::endl;
		return 1;
	}

	const int column = 25;
	const int column2 = 25;

	std::string binary;
	std::cout << centerNums("Binary", column) << centerNums("Decimal", column2) << std::endl;
	std::cout << centerNums("", column) << centerNums("", column2) << std::endl;
	//std::cout << std::string(column + column2, '-') << std::endl;

	char ch;
	while (true)
	{

		binary.clear();

		while (infile.get(ch))
		{
			if (!std::isspace(static_cast<unsigned char>(ch)))
				break;
		}

		if (infile.eof())
			break;

		binary += ch;

		while (infile.get(ch))
		{
			if (std::isspace(static_cast<unsigned char>(ch)))
				break;
			binary += ch;
		}

		if (binary.empty())
			break;

			int decimal = 0;
			bool bad = false;
			bool letorspc = false;
			bool start = false;

			for (char Binum : binary)
			{
				if ((Binum >= 'A' && Binum <= 'Z') || (Binum >= 'a' && Binum <= 'z'))
				{
					letorspc = true;
					break;
				}

				if (Binum == '_')
				{
					if (!start)
						continue;
					else
					{
						letorspc = true;
						break;
					}
				}

				if (Binum == '0' || Binum == '1')
				{
					start = true;
					decimal = decimal * 2 + (Binum - '0');
				}
				else
				{
					bad = true;
					break;
				}
			}

			if (letorspc)
				std::cout << centerNums("Bad digit on input", column) << std::endl;
			else if (bad)
				std::cout << centerNums(binary, column) << std::endl;
			else
				std::cout << centerNums(binary, column) << centerNums(std::to_string(decimal), column2) << std::endl;
	}

	infile.close();
	return 0;
}