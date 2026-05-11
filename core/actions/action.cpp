#include "action.h"
#include <string>

Action::Action()
{

}

Action::Action(const std::string& name, const std::string& type)
{
	this->m_name = name;
	this->m_type = type;
}

std::string& Action::name()
{
	return this->m_name;
}

std::string& Action::type()
{
	return this->m_type;
}

const std::string& Action::name() const
{
	return this->m_name;
}

const std::string& Action::type() const
{
	return this->m_type;
}
