#include "Hand.h"

// 현재 손가락 수를 반환
int Hand::getFingers() const {
    return fingers;
}

// 손가락 수가 1개 이상이면 true 반환
bool Hand::isActive() const {
    return fingers > 0;
}

// 0~4만 허용, 범위를 벗어나면 기존 값 유지
bool Hand::setFingers(int count) {
    if (count < 0 || count > 4) {
        return false;
    }

    fingers = count;
    return true;
}