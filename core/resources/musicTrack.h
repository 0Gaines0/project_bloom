#pragma once

#include <string>
class MusicTrack
{
	private:
		std::string m_name;
		std::string m_path;
		float m_volume;

	public:
		MusicTrack(const std::string& name, const std::string& path, const float volume);

		const std::string path() const;

		const float volume() const;
		void setVolume(const float volume);

};
