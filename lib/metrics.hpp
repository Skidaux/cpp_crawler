#include <fstream>
#include <sstream>
#include <thread>
#include <atomic>
#include <chrono>
#include <functional>
#include <unistd.h>

struct Metrics
{

    struct CpuTimes
    {
        long long idle = 0;
        long long total = 0;
    };

private:
    std::atomic<bool> running_{false};
    std::atomic<long long> mem_usage_{0};
    std::atomic<double> cpu_usage_{0};
    std::thread worker_;
    std::function<void(long long, double)> on_sample_;
    CpuTimes prev_cpu_;

    inline long long readMemory()
    {

        std::ifstream statm("/proc/self/statm");
        long long rss_pages = 0;
        if (statm >> rss_pages >> rss_pages)
        {
            return rss_pages * sysconf(_SC_PAGE_SIZE);
        }
        return 0;
    };

    // ---- cpu ----

    inline CpuTimes readCpuTimes()
    {
        std::ifstream stat("/proc/stat");
        std::string line;
        std::getline(stat, line); // first line: aggregate "cpu ..."

        std::istringstream ss(line);
        std::string cpu_label;
        ss >> cpu_label; // discard "cpu"

        long long user, nice, system, idle, iowait, irq, softirq, steal;
        ss >> user >> nice >> system >> idle >> iowait >> irq >> softirq >> steal;

        long long idle_time = idle + iowait;
        long long total_time = user + nice + system + idle + iowait + irq + softirq + steal;

        return {idle_time, total_time};
    }

    inline double readCpu()
    {
        CpuTimes current = readCpuTimes();

        long long delta_idle = current.idle - prev_cpu_.idle;
        long long delta_total = current.total - prev_cpu_.total;

        double usage = 0.0;
        if (delta_total > 0)
        {
            usage = (1.0 - (double)delta_idle / (double)delta_total) * 100.0;
        }

        prev_cpu_ = current;
        return usage;
    }

    void start(std::chrono::milliseconds interval = std::chrono::milliseconds(400))
    {
        running_ = true;
        worker_ = std::thread([this, interval]
                              {
            while (running_) {
                mem_usage_.store(readMemory(), std::memory_order_relaxed);
                cpu_usage_.store(readCpu(), std::memory_order_relaxed);

                if (on_sample_) {
                    on_sample_(mem_usage_.load(std::memory_order_relaxed), cpu_usage_.load(std::memory_order_relaxed));
                }
                std::this_thread::sleep_for(interval);
            } });
    };

    void stop()
    {
        running_ = false;
        if (worker_.joinable())
            worker_.join();
    };

    void onSample(std::function<void(long long, double)> cb)
    {
        on_sample_ = std::move(cb);
    }

    ~Metrics() { stop(); }

    long long memUsage() const { return mem_usage_.load(std::memory_order_relaxed); }
    double cpuUsage() const { return cpu_usage_.load(std::memory_order_relaxed); }
};