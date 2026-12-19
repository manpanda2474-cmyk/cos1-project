#include "TestRunner.h"

TestRunner::TestRunner() :
	m_testOver(false),
	m_pTestGenerator(new TestGenerator())
{}

TestRunner::~TestRunner()
{
	delete m_pTestGenerator;
	m_pTestGenerator = nullptr;
}

bool TestRunner::isTestOver() const
{
	return m_testOver;
}
bool TestRunner::isTestStarted() const {
	return m_startTime != Clock::time_point{};
}

int TestRunner::getCurrentWPM() const {
	if (m_startTime == Clock::time_point{}) { // if not started
		return 0;
	}

	size_t correct = 0;

	if (m_testWords.size() == 0) {
		size_t c = 0;
		for (const auto& word : m_typedWords) {
			for (const auto& _ : word) {
				c++;
			}
		}

		c += (int)m_typedWords.size() - 1;

		double wpm = (c / 5.0) / std::chrono::duration<double, std::ratio<60>>(Clock::now() - m_startTime).count();
		return (int)wpm;
	}

	for (size_t i = 0; i < m_typedWords.size(); i++) {
		if (i >= m_testWords.size()) {
			continue;
		}

		const std::string& typed = m_typedWords[i];
		const std::string& target = m_testWords[i];

		for (size_t c = 0; c < typed.size(); c++) {
			if (c >= target.size()) {
				continue;
			}
			else if (typed[c] == target[c]) {
				correct++;
				continue;
			}
		}
		if (i < m_typedWords.size() - 1) { // if there is a next word
			if (target == typed) { // add spaces
				correct++;
			}
		}
	}

	double out = (correct / 5.0) / std::chrono::duration<double, std::ratio<60>>(Clock::now() - m_startTime).count();
	return (int)out;
}

testResults TestRunner::getResults() const {
	testResults out{};
	if (!m_testOver) {
		return out;
	}

	int& correct = out.char_correct;
	int& incorrect = out.char_incorrect;
	int& extra = out.char_extra;
	int& missed = out.char_missed;

	for (size_t i = 0; i < m_typedWords.size(); i++) {
		if (i >= m_testWords.size()) {
			continue;
		}
		std::string typed = m_typedWords[i];
		std::string target = m_testWords[i];

		for (size_t c = 0; c < typed.size(); c++) {
			if (c >= target.size()) {
				extra++;
				continue;
			}
			else if (typed[c] == target[c]) {
				correct++;
				continue;
			}
			else {
				incorrect++;
			}
		}

		if (i < m_typedWords.size() - 1) { // if there is a next word
			if (target == typed) { // add spaces
				correct++;
			}
			else {
				incorrect++;
			}
			if (target.size() >= typed.size()) {
				missed += static_cast<int>(target.size() - typed.size());
			}
		}
	}

	out.wpm = (correct / 5.0) / std::chrono::duration<double, std::ratio<60>>(m_endTime - m_startTime).count();
	out.wpmRaw = ((static_cast<double>(correct) + incorrect + extra) / 5) / std::chrono::duration<double, std::ratio<60>>(m_endTime - m_startTime).count();
	out.acc = correct / (static_cast<double>(correct) + incorrect + extra);
	//out.time = (double)std::chrono::duration_cast<std::chrono::seconds>(m_endTime - m_startTime).count();
	out.time = std::chrono::duration<double>(m_endTime - m_startTime).count();

	return out;
}