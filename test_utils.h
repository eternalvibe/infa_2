#ifndef TEST_UTILS_H
#define TEST_UTILS_H

#include <cassert>
#include <stdexcept>

// ћакрос дл€ проверки, что выражение выбрасывает ожидаемое исключение
#define ASSERT_THROW(statement, exc_type) \
    do { \
        try { statement; assert(false && "Expected exception"); } \
        catch (const exc_type&) {} \
    } while(0)

#endif