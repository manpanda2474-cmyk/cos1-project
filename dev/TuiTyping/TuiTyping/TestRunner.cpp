#include "TestRunner.h"

TestRunner::TestRunner() :
	m_pTestGenerator(new TestGenerator()),
	m_testOver(false)
{}

bool TestRunner::isTestOver() const
{
	return m_testOver;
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

	for (int i = 0; i < m_typedWords.size(); i++) {
		if (i >= m_testWords.size()) {
			continue;
		}
		std::string typed = m_typedWords[i];
		std::string target = m_testWords[i];

		for (int c = 0; c < typed.size(); c++) {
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

		int diff = typed.size() - target.size();
		missed += diff > 0 ? diff : 0;
	}

	out.wpm = (correct / 5.0) / std::chrono::duration_cast<std::chrono::minutes>(m_endTime - m_startTime).count();
	out.wpmRaw = ((static_cast<double>(correct) + incorrect + extra) / 5) / std::chrono::duration_cast<std::chrono::minutes>(m_endTime - m_startTime).count();
	out.acc = correct / (static_cast<double>(correct) + incorrect + extra);
	out.time = std::chrono::duration_cast<std::chrono::seconds>(m_endTime - m_startTime).count();

	return out;
}