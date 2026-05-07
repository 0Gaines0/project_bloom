#include "fileIO.h"
#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

FileIO::FileIO()
{

}

FileIO::FileIO(const std::string& filePath)
{
	this->readConfigFile(filePath);
}

FileIO::~FileIO()
{

}

std::vector<std::string> FileIO::getConfigData() const
{
	return this->configData;
}

void FileIO::readConfigFile(const std::string& filePath)
{
	std::ifstream input(filePath);

	for (std::string line; getline(input,line);)
	{
		this->configData.push_back(line);
	}
}

std::vector<std::vector<int>> FileIO::readLevelFileIn (const std::string& levelPath)
{

	std::ifstream input(levelPath);
	std::vector<std::vector<int>> layout;

	std::string line;
	while (std::getline(input, line))
	{
		std::vector<int> row;
		std::stringstream stringStream(line);
		std::string cell;

		while (std::getline(stringStream, cell, ','))
		{
			try 
			{
				row.push_back(std::stoi(cell));
			}
			catch(...)
			{
				row.push_back(69);
			}
		}
		layout.push_back(row);

	}

	return layout;

}
