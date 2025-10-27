class ExamTracker {
private:
    map<int, int> tracker;        // time → score
    map<int, long long> prefix;   // time → prefix sum up to this time

public:
    void record(int time, int score) {
        int oldScore = 0;

        // If time already exists, find old score
        auto it = tracker.find(time);
        if (it != tracker.end())
            oldScore = it->second;

        tracker[time] = score;
        long long diff = (long long)score - oldScore;

        // Update prefix sums only from this time onwards
        auto itPref = prefix.lower_bound(time);
        if (itPref == prefix.begin()) {
            long long before = 0;
            if (itPref != prefix.end() && itPref->first == time)
                before = prefix[time];
            else if (itPref != prefix.begin())
                before = prev(itPref)->second;

            long long newVal = before + score;
            prefix[time] = newVal;
            itPref = next(prefix.find(time));
        }

        // Increment all future prefix sums by diff
        for (; itPref != prefix.end(); ++itPref)
            itPref->second += diff;

        // If new time wasn't in prefix
        if (prefix.find(time) == prefix.end()) {
            long long val = 0;
            auto itPrev = prefix.lower_bound(time);
            if (itPrev != prefix.begin()) val = prev(itPrev)->second;
            prefix[time] = val + score;
        }
    }

    long long totalScore(int startTime, int endTime) {
        if (prefix.empty()) return 0;

        auto itEnd = prefix.upper_bound(endTime);
        if (itEnd == prefix.begin()) return 0;
        --itEnd;
        long long sumEnd = itEnd->second;

        auto itStart = prefix.lower_bound(startTime);
        if (itStart == prefix.begin()) return sumEnd;
        --itStart;
        long long sumStart = itStart->second;

        return sumEnd - sumStart;
    }
};
