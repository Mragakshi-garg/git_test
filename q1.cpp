
#include <bits/stdc++.h>
using namespace std;

bool isNStraightHand(vector<int>& hand, int groupSize) {
    int n = hand.size();

    if (n % groupSize != 0)
        return false;

    map<int, int> mp;

    for (int x : hand)
        mp[x]++;

    while (!mp.empty()) {
        int start = mp.begin()->first;

        for (int i = 0; i < groupSize; i++) {
            long long x = (long long)start + i;

            auto it = mp.find(x);

            if (it == mp.end())
                return false;

            it->second--;

            if (it->second == 0)
                mp.erase(it);
        }
    }

    return true;
}

int main() {
    int n, groupSize;
    cin >> n >> groupSize;

    vector<int> hand(n);

    for (int i = 0; i < n; i++)
        cin >> hand[i];

    cout << (isNStraightHand(hand, groupSize) ? "true" : "false");

    return 0;
}
