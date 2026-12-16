#pragma once
#include <string>
#include <vector>
#include "models.hpp"

namespace taskflow {
    class IReportStrategy {
    public:
        virtual ~IReportStrategy() = default;
        virtual std::string generate(const std::vector<Task>& tasks) const = 0;
    };

    class SummaryReport : public IReportStrategy {
    public:
        std::string generate(const std::vector<Task>& tasks) const override;
    };

    class AnalyticsService {
        SummaryReport default_report_;
    public:
        std::string build_report(const std::vector<Task>& tasks) const;
    };
}
