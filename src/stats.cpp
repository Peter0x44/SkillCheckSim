#include "stats.h"

#ifdef __EMSCRIPTEN__
#include <emscripten/em_js.h>

// localStorage throws if the browser is set to block it, the game should still work then
EM_JS(void, LoadFromBrowser, (int* values, int count), {
	try {
		const saved = JSON.parse(localStorage.getItem("skillchecksim.stats"));
		if (Array.isArray(saved) && saved.length === count)
			HEAP32.set(saved, values >> 2);
	} catch (e) {
		console.warn("Couldn't load stats", e);
	}
});

EM_JS(void, SaveToBrowser, (const int* values, int count), {
	try {
		const start = values >> 2;
		localStorage.setItem("skillchecksim.stats", JSON.stringify(Array.from(HEAP32.subarray(start, start + count))));
	} catch (e) {
		console.warn("Couldn't save stats", e);
	}
});

EM_JS(void, DeleteFromBrowser, (void), {
	try {
		localStorage.removeItem("skillchecksim.stats");
	} catch (e) {
		console.warn("Couldn't delete stats", e);
	}
});

stats LoadStats(void)
{
	stats scores = {};
	LoadFromBrowser((int*)&scores, sizeof(scores) / sizeof(int));
	return scores;
}

void SaveStats(const stats& scores)
{
	SaveToBrowser((const int*)&scores, sizeof(scores) / sizeof(int));
}

void DeleteStats(void)
{
	DeleteFromBrowser();
}

#else
#include <cstdio>
#include <fstream>

stats LoadStats(void)
{
	// TODO seralize into/outof json or ini?
	stats scores = {};
	std::ifstream file("file.bin", std::ifstream::binary);
	if (file.is_open() && !file.read((char*)&scores, sizeof(scores)))
	{
		scores = {}; // File is too short
	}
	return scores;
}

void SaveStats(const stats& scores)
{
	std::ofstream file("file.bin", std::ofstream::binary);
	if (file.is_open())
	{
		file.write((const char*)&scores, sizeof(scores));
	}
}

void DeleteStats(void)
{
	std::remove("file.bin");
}
#endif
