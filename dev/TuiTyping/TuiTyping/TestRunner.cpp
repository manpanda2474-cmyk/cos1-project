#include "TestRunner.h"

TestRunner::TestRunner() :
	m_startTime(Clock::now()),
	m_testOver(false)
{}

bool TestRunner::isTestOver() const
{
	return m_testOver;
}