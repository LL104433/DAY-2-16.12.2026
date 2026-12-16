#include "analytics.hpp"
#include <map>
#include <sstream>
#include <iomanip>

namespace taskflow {
    std::string SummaryReport::generate(const std::vector<Task>& tasks) const {
        int total = static_cast<int>(tasks.size());
        int done = 0;
        std::map<int, int> by_prio;
        for (const auto& t : tasks) {
            if (t.is_done) done++;
            by_prio[t.priority]++;
        }
        double rate = total > 0 ? (static_cast<double>(done) / total * 100.0) : 0.0;
        std::ostringstream out;
        out << "=== Сводный отчет TaskFlow ===\n"
            << "Всего задач: " << total << " | Выполнено: " << done
            << " (" << std::fixed << std::setprecision(1) << rate << "%)\n"
            << "По приоритетам: ";
        for (const auto& [p, cnt] : by_prio) {
            out << "P" << p << "=" << cnt << " ";
        }
        return out.str();
    }

    std::string AnalyticsService::build_report(const std::vector<Task>& tasks) const {
        return default_report_.generate(tasks);
    }
}
