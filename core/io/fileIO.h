#pragma once
#include <fstream>
#include <vector>


class FileIO {
	
	public:
		FileIO();
		FileIO(const std::string& filePath);
		~FileIO();

		std::vector<std::string> getConfigData() const;
		std::vector<std::vector<int>> readLevelFileIn (const std::string& levelPath);

	private:
		void readConfigFile(const std::string& filePath);
		std::vector<std::string> configData;
				
};
