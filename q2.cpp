#include <bits/stdc++.h>
using namespace std;

string solve(int reference_day, vector<Zone>& zones, vector<SupplyLog>& supply_logs, vector<MeterReading>& meter_readings, vector<LeakageReport>& leakage_reports, vector<MaintenanceLog>& maintenance_logs) {
    int n = zones.size();
    unordered_map<string, int> z_map;
    for (int i = 0; i < n; i++) {
        z_map[zones[i].zone_id] = i;
    }

    vector<long long> sup(n, 0), con(n, 0);
    vector<bool> hi_lk(n, false);
    vector<int> lk_cnt(n, 0), m_day(n, -1);
    vector<string> m_typ(n, "NONE");

    // 1. Process Supply Logs
    for (const auto& x : supply_logs) {
        if (z_map.count(x.zone_id) && x.supply_day >= 1 && x.supply_day <= reference_day && x.supplied_litres >= 0) {
            sup[z_map[x.zone_id]] += x.supplied_litres;
        }
    }

    // 2. Process Meter Readings
    for (const auto& x : meter_readings) {
        if (z_map.count(x.zone_id) && x.reading_day >= 1 && x.reading_day <= reference_day && x.consumed_litres >= 0 && 
            (x.meter_type == "HOUSEHOLD" || x.meter_type == "COMMERCIAL" || x.meter_type == "INDUSTRIAL")) {
            con[z_map[x.zone_id]] += x.consumed_litres;
        }
    }

    // 3. Process Leakage Reports
    for (const auto& x : leakage_reports) {
        if (z_map.count(x.zone_id) && x.report_day >= 1 && x.report_day <= reference_day && 
            (x.severity == "LOW" || x.severity == "MEDIUM" || x.severity == "HIGH")) {
            int id = z_map[x.zone_id];
            if (x.severity == "HIGH") {
                hi_lk[id] = true;
                lk_cnt[id]++;
            } else if (x.severity == "MEDIUM") {
                lk_cnt[id]++;
            }
        }
    }

    // 4. Process Maintenance Logs
    for (const auto& x : maintenance_logs) {
        if (z_map.count(x.zone_id) && x.maintenance_day >= 1 && x.maintenance_day <= reference_day && 
            (x.maintenance_type == "INSPECTION" || x.maintenance_type == "REPAIR" || x.maintenance_type == "SHUTDOWN")) {
            int id = z_map[x.zone_id];
            if (x.maintenance_day >= m_day[id]) {
                m_day[id] = x.maintenance_day;
                m_typ[id] = x.maintenance_type;
            }
        }
    }

    vector<tuple<int, int, long long, int, string>> list;

    // 5. Calculate Scores and Build Result List
    for (int i = 0; i < n; i++) {
        long long loss = sup[i] - con[i];
        long long pct = 0;
        if (sup[i] > 0) {
            long long val = loss * 100LL;
            pct = val / sup[i];
            if (val < 0 && val % sup[i] != 0) {
                pct--;
            }
        }

        int score = 0;
        if (pct > zones[i].expected_loss_percent) score += 4;
        if (pct >= zones[i].expected_loss_percent + 10) score += 4;
        if (loss >= 10000) score += 3;
        if (hi_lk[i]) score += 4;
        if (lk_cnt[i] >= 2) score += 3;
        if (m_typ[i] == "NONE") score += 2;
        if (m_typ[i] == "SHUTDOWN") score += 3;
        if (con[i] > sup[i]) score += 5;

        if (score >= 7) {
            int prio = (score >= 12) ? 0 : 1;
            string tag = (prio == 0) ? "CRITICAL" : "WARNING";
            string info = zones[i].zone_name + "-" + tag + "-" + to_string(score) + "-" + to_string(pct);
            list.push_back(make_tuple(prio, -score, -pct, zones[i].input_index, info));
        }
    }

    if (list.empty()) return "NA";

    // 6. Sort and Format Output
    sort(list.begin(), list.end());

    string ans = "";
    for (size_t i = 0; i < list.size(); i++) {
        if (i > 0) ans += "#";
        ans += get<4>(list[i]);
    }

    return ans;
}