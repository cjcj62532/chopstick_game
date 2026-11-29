#pragma once

class Hand {
private:
	int fingers = 1;

public:
	int getFingers() const;
	bool isActive() const;
	bool setFingers(int count);
};
