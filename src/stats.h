#pragma once

struct stats
{
	int bloodpoints;
	int skillchecksmissed;
	int maxcombo;
	int skillchecksmissedinarow;
	int combo;

	int greatskillcheckhit;
	int goodskillcheckhit;
	int greatskillcheckhitinarow;
	int goodskillcheckhitinarow;

	int totalskillchecks;
	int maxgreatskillcheckshitinarow;
	//bool secretachievement;
	// easter egg achievement - decide what to do later
};

// Stats are kept in file.bin, or in the browser's localStorage on web
stats LoadStats(void); // All 0 if nothing is saved
void SaveStats(const stats& scores);
void DeleteStats(void);
