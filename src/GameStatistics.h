#pragma once

#include <algorithm>

class GameStatistics
{
private:
    int piecesPlaced = 0;

    int singleClears = 0;
    int doubleClears = 0;
    int tripleClears = 0;
    int tetrisClears = 0;

    int tSpinCount = 0;
    int maxCombo = 0;
    int perfectClears = 0;

    int garbageCancelled = 0;

    double elapsedSeconds = 0.0;

public:
    // Reset toàn bộ dữ liệu khi bắt đầu ván mới
    void Reset()
    {
        *this = GameStatistics{};
    }

    // Cập nhật thời gian chơi
    void UpdateTime(double deltaTime)
    {
        if (deltaTime > 0.0)
        {
            elapsedSeconds += deltaTime;
        }
    }

    // Ghi nhận thống kê khi một khối được khóa
    void RecordLock(
        int cleared,
        bool tSpin,
        int combo,
        bool perfectClear)
    {
        ++piecesPlaced;

        switch (cleared)
        {
            case 1:
                ++singleClears;
                break;

            case 2:
                ++doubleClears;
                break;

            case 3:
                ++tripleClears;
                break;

            case 4:
                ++tetrisClears;
                break;

            default:
                break;
        }

        if (tSpin)
        {
            ++tSpinCount;
        }

        if (cleared > 0)
        {
            maxCombo = std::max(maxCombo, combo + 1);
        }

        if (perfectClear && cleared > 0)
        {
            ++perfectClears;
        }
    }

    // Ghi nhận số hàng rác đã triệt tiêu
    void RecordGarbageCancelled(int count)
    {
        if (count > 0)
        {
            garbageCancelled += count;
        }
    }

    // Các hàm lấy thông tin thống kê

    int GetPiecesPlaced() const
    {
        return piecesPlaced;
    }

    int GetSingleClears() const
    {
        return singleClears;
    }

    int GetDoubleClears() const
    {
        return doubleClears;
    }

    int GetTripleClears() const
    {
        return tripleClears;
    }

    int GetTetrisClears() const
    {
        return tetrisClears;
    }

    int GetTSpinCount() const
    {
        return tSpinCount;
    }

    int GetMaxCombo() const
    {
        return maxCombo;
    }

    int GetPerfectClears() const
    {
        return perfectClears;
    }

    int GetGarbageCancelled() const
    {
        return garbageCancelled;
    }

    double GetElapsedSeconds() const
    {
        return elapsedSeconds;
    }

    double GetPPS(double seconds) const
    {
        if (seconds <= 0.0)
        {
            return 0.0;
        }

        return static_cast<double>(piecesPlaced) / seconds;
    }
};