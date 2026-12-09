#include "set_7.hpp"
#include "set_8.hpp"
#include <cstddef>
#include <cstdint>
#include <cassert>
#include <deque>
#include <exception>
#include <ios>
#include <iostream>
#include <iterator>
#include <utility>
#include <vector>
#include <algorithm>
#include <functional>
#include <thread>
#include <chrono>
#include <string>
#include <tuple>
#include <unordered_map>
#include <list>
#include <optional>

using namespace std;

// problem 1
class SimulationFrameStore {
    private:
        struct ChannelData {
            std::vector<int64_t> timestamps {};
            std::vector<std::string> payloads {};
        };

        std::unordered_map<std::string, ChannelData> channels {};
    public:
        // method
        void record(const std::string& topic, int64_t timestamp_ms, std::string payload) {
            // lookup in hashmap
            auto& channel = channels[topic];

            if (!channel.timestamps.empty() && timestamp_ms <= channel.timestamps.back()) {
                std::cout << "Recorded timestamp: " << timestamp_ms << " is stale compared to last recorded " << channel.timestamps.back() << " \n";
                std::cout << "Recording is skipped!";
                return;
            }

            channel.timestamps.push_back(timestamp_ms);
            channel.payloads.push_back(std::move(payload));
            std::cout << "Recorded new payload in timestamp: " << timestamp_ms << " \n";
            return;
        }

        std::string_view get_state_at(const std::string& topic, int64_t query_ms) const {
            auto channel = channels.find(topic);
            if (channel == channels.end()) {
                std::cout << "Get state topic: " << topic << " not found!\n";
                return "";
            }

            const auto& ts = channel->second.timestamps;           
            // perform a binary search
            auto it = std::upper_bound(
                ts.begin(), ts.end(), query_ms
            );
            std::cout << "get state \n";
            std::cout << "check it val: " << *it << "\n";
            
            // query_ms is earlier than recorded timestamp
            if (it == ts.begin()) {
                return "";
            }

            auto idx = static_cast<size_t>(
                std::distance(ts.begin(), it) - 1
            );

            return channel->second.payloads[idx];
        }
};

void run_sim_frame_store() {
    SimulationFrameStore sim_frame_store = SimulationFrameStore();
    std::cout << "recording topic a @ timestamp_ms 50\n";
    sim_frame_store.record("a", 50, "123345");
    std::cout << "recording topic a @ timestamp_ms 40\n";
    sim_frame_store.record("a", 40, "22");
    std::cout << "recording topic a @ timestamp_ms 60\n";
    sim_frame_store.record("a", 60, "11");
    std::cout << "recording topic a @ timestamp_ms 70\n";
    sim_frame_store.record("a", 70, "000");
    std::cout << "recording topic a @ timestamp_ms 80\n";
    sim_frame_store.record("a", 80, "1asdasd23345");
    std::cout << "recording topic a @ timestamp_ms 90\n";
    sim_frame_store.record("a", 90, "ffff");
    std::string_view res = sim_frame_store.get_state_at("a", 65);
    std::cout << "\n final output: " << res << "\n";
}

// problem 2
std::vector<std::vector<std::tuple<int64_t, std::string>>> channels_1 = {
    {{100, "ch0_a"}, {300, "ch0_b"}, {500, "ch0_c"}},  // Channel 0
    {{100, "ch1_a"}, {200, "ch1_b"}, {500, "ch1_c"}},  // Channel 1
    {},                                                 // Channel 2 (empty)
    {{150, "ch3_a"}, {300, "ch3_b"}}                    // Channel 3
};

void merge_log_channels(const std::vector<std::vector<std::tuple<int64_t, std::string>>>& channels) {
    std::vector<std::tuple<int64_t, std::size_t, std::size_t, std::string>> min_heap {};

    for (std::size_t channel_idx = 0; channel_idx < channels.size(); ++channel_idx) {
        // unpack
        const auto& channel = channels[channel_idx];
        if(!channel.empty()) {
            const auto& [timestamp, message_id] = channel[0];
            min_heap.push_back({timestamp, channel_idx, 0, message_id});
        } 
    }

    // convert to min heap
    std::make_heap(min_heap.begin(), min_heap.end(), std::greater<>{});

    // results
    std::vector<std::string> results {};

    while (!min_heap.empty()) {
        // heappop
        // moves the smallest val el to the end of vector
        std::pop_heap(min_heap.begin(), min_heap.end(), std::greater<>{});
        // read and get the last value before deleting
        auto [timestamp, channel_idx, item_idx, message_id] = std::move(min_heap.back());
        // remove last el from vector
        min_heap.pop_back();

        // update
        results.push_back(std::move(message_id));


        std::size_t next_idx = item_idx + 1;

        if (next_idx < channels[channel_idx].size()) {
            const auto& [next_timestamp, next_message_id] = channels[channel_idx][next_idx];
            
            // heap push
            // step 1: add back to end of heap
            min_heap.push_back({next_timestamp, channel_idx, next_idx, next_message_id});
            // heap it
            std::push_heap(min_heap.begin(), min_heap.end(), std::greater<>{});
        }
    }

    for (std::size_t i = 0; i < results.size(); ++i) {
        std::cout << "\noutput vector val of idx: " << i << " and val: " << results[i];
    }

    return;
}

// question 3
using Intervals = std::pair<int64_t, int64_t>;

std::vector<Intervals> alert_1 = {{500, 600}, {100, 200}, {220, 300}, {321, 400}};
int64_t gap_1 = 20;

std::vector<Intervals> alert_2 = {{100, 500}, {150, 200}, {250, 300}, {510, 520}};
int64_t gap_2 = 10;

std::vector<Intervals> alert_3 = {{10, 20}, {20, 30}, {31, 40}, {10, 20}};
int64_t gap_3 = 0;

std::vector<Intervals> alert_4 = {};
int64_t gap_4 = 0;

std::vector<Intervals> consolidate_safety_alerts(const std::vector<Intervals>& intervals, int64_t gap) {
    // 1. sort into a merged vector
    // copy and sort from start to end
    std::vector<Intervals> sorted_intervals = intervals;
    std::sort(sorted_intervals.begin(), sorted_intervals.end());

    // 2. create new merged vector
    std::vector<Intervals> merged = {};

    // 3. get the first element of sorted vector and add to merge
    if (sorted_intervals.empty()) {
        return {};
    }

    std::pair<int64_t, int64_t> first = std::move(sorted_intervals.front());
    // dont duplicate just move it
    merged.push_back(std::move(first));

    // loop
    std::cout << "\n";
    for (std::size_t idx = 0; idx < sorted_intervals.size(); ++idx) {
        const auto& [curr_start_t, curr_end_t] = sorted_intervals[idx];
        std::cout << "loop index: " << idx << " start: " << curr_start_t << " end: " << curr_end_t << ". \n";

        // part 1
        // check if the next windows' first el is within range of the last window's el
        // get the higher of the last prev_end_t vs curr_end_t
        const auto& [prev_start_t, prev_end_t] = merged.back();

        if (curr_start_t <= (prev_end_t + gap)) {
            int64_t val = std::max(prev_end_t, curr_end_t);
            merged.back().second = val;
            continue;
        }

        // part 2
        // if it is out of bounds. push to the merged
        merged.push_back({curr_start_t, curr_end_t});
    }
    std::cout << "\n check final ouput \n";
    for (std::size_t idx = 0; idx < merged.size(); ++idx) {
        const auto& [start, end] = merged[idx];
        std::cout << "idx: " << idx << " val: ["<< start << ", " << end << "] \n";
    }

    return merged;
}

using Telemetry = std::pair<int64_t, double>;
std::vector<Telemetry> reading_1 = {{0, 30.0}, {500, 25.0}, {1000, 20.0}, {1001, 5.0}, {2500, 1.0}};
int64_t window_1 = 1000;

std::vector<Telemetry> reading_2 = {
    {100, 20.0}, {400, 18.0}, {600, 5.0}, {601, 6.0}
};
int64_t window_2 = 500;

std::vector<Telemetry> reading_3 = {
    {0, 10.0}, {200, 15.0}, {400, 22.0}, {600, 18.0}, {800, 20.0}, {1500, 8.0}
};
int64_t window_3 = 1000;

double detect_speed_drop_hikes(const std::vector<Telemetry>& reading, int64_t window) {
    // O(N^2) method
    if (reading.empty()) {
        return 0.0;
    }

    double max = 0;
    double max_delta = 0;
    std::size_t j_val = 0;
    
    for (std::size_t idx = 0; idx < reading.size(); ++idx) {
        std::cout << "\nouter loop idx: " << idx << " reading: " << reading[idx].first << ", " << reading[idx].second << ". \n"; 
        const auto& [start_time, prev_speed] = reading[idx];
        
        max = prev_speed;

        j_val = j_val + 1;
        
        for (std::size_t jidx = j_val; jidx < reading.size(); ++jidx) {
            std::cout << "\n---->>>> inner loop idx: " << jidx << " reading: " << reading[jidx].first << ", " << reading[jidx].second << ". \n";
            // check within window first
            const auto& [curr_time, curr_speed] = reading[jidx];

            // skip if not within range, go next round
            if (curr_time > (start_time + window)) {
                std::cout << "\n current time: " << curr_time << " is outside of window: " << (start_time + window) << ". ";
                break;
            }
            
            // we go next
            // update delta first
            if ((curr_speed < max) && (max - curr_speed) > max_delta) {
                max_delta = max - curr_speed;
            }

            if(curr_speed > max) {
                max = curr_speed;
            }           
        }
        std::cout << "\ncheck max: " << max << ", check max delta: " << max_delta;
    }

    std::cout << "\nExpected Value: " << max_delta << "\n";

    return max_delta;
}

double detect_speed_drop_spikes_optimized(const std::vector<Telemetry>& readings, int64_t window_ms) {
    // keep only the index markings
    std::deque<std::size_t> deque {};
    double max_drop = 0.0;

    for (std::size_t i = 0; i < readings.size(); ++i) {
        const auto& [curr_ts, curr_speed] = readings[i];

        std::cout << "\n check iteration: " << i << " curr_ts: " << curr_ts << ", curr_speed: " << curr_speed <<". ";

        // time out of range pop it
        while (!deque.empty() && ((curr_ts - readings[deque.front()].first) > window_ms)) {
            deque.pop_front();
        }

        // future speed needs to be more than current speed to be able to
        // get the most
        while (!deque.empty() && readings[deque.back()].second <= curr_speed) {
            deque.pop_back();
        }

        // front val guaranteed to have max speed
        deque.push_back(i);

        std::cout << "check curr index for max val: " << "";

        // compute max speed drop
        double drop = readings[deque.front()].second - curr_speed;
        max_drop = std::max(drop, max_drop);
    }

    return max_drop;
}

#include <cassert>
#include <iostream>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <variant>

struct ConfigNode {
    using Map = std::map<std::string, ConfigNode>;
    using Scalar = std::variant<int, double, bool, std::string>;

    std::variant<Scalar, std::unique_ptr<Map>> value;

    // Scalar constructors
    ConfigNode(int v) : value(Scalar{v}) {}
    ConfigNode(double v) : value(Scalar{v}) {}
    ConfigNode(bool v) : value(Scalar{v}) {}
    ConfigNode(const char* v) : value(Scalar{std::string(v)}) {}
    ConfigNode(std::string v) : value(Scalar{std::move(v)}) {}
    ConfigNode(Scalar s) : value(std::move(s)) {}

    // Nested map constructor (lets you write JSON-like brace syntax!)
    ConfigNode(std::initializer_list<std::pair<const std::string, ConfigNode>> init)
        : value(std::make_unique<Map>(init)) {}

    // Deep-copy constructor & assignment (so copying ConfigNode never shares pointers!)
    ConfigNode(const ConfigNode& other) {
        if (other.is_map()) {
            value = std::make_unique<Map>(other.as_map());
        } else {
            value = other.as_scalar();
        }
    }
    ConfigNode& operator=(const ConfigNode& other) {
        if (this != &other) {
            ConfigNode tmp(other);
            std::swap(value, tmp.value);
        }
        return *this;
    }
    ConfigNode(ConfigNode&&) noexcept = default;
    ConfigNode& operator=(ConfigNode&&) noexcept = default;

    bool is_map() const { return std::holds_alternative<std::unique_ptr<Map>>(value); }
    bool is_scalar() const { return std::holds_alternative<Scalar>(value); }
    Map& as_map() { return *std::get<std::unique_ptr<Map>>(value); }
    const Map& as_map() const { return *std::get<std::unique_ptr<Map>>(value); }
    Scalar& as_scalar() { return std::get<Scalar>(value); }
    const Scalar& as_scalar() const { return std::get<Scalar>(value); }

    bool operator==(const ConfigNode& other) const {
        if (is_map() != other.is_map()) return false;
        return is_map() ? (as_map() == other.as_map()) : (as_scalar() == other.as_scalar());
    }

};

std::ostream& operator<<(std::ostream& os, const ConfigNode& node) {
    if (node.is_scalar()) {
        std::visit([&os](const auto& v) { os << std::boolalpha << v; }, node.as_scalar());
    } else {
        os << "{ ";
        for (const auto& [k, v] : node.as_map()) {
            os << k << ": " << v << ", ";
        }
        os << "}";
    }
    return os;
}

// Throws std::invalid_argument or std::out_of_range on any invalid override path/type
ConfigNode apply_dot_overrides(
    const ConfigNode& base_config,
    const std::unordered_map<std::string, ConfigNode>& overrides
);


// void apply_overrides(const ConfigNode& base_conf, std::unordered_map<std::string, ConfigNode> overrides) {
//     ConfigNode result = base_conf;
    
//     for (const auto& [key, val] : overrides) {
//         std::cout << "\ncheck key: " << key << ", val: ";
//         if (val.is_scalar()) {
//             std::visit([](const auto& v) {std::cout << std::boolalpha << v; }, val.as_scalar());
//         } else {
//             std::cout << "{map}";
//         }
//         std::cout << "\n";

//         // split
//         std::vector <std::string> keys = {};
//         std::size_t start = 0;
        
//         while (true) {
//             size_t pos = key.find('.', start);
//             if (pos == std::string::npos) {
//                 keys.emplace_back(key.substr(start));
//                 break;
//             }

//             keys.emplace_back(key.substr(start, pos - start));
//             start = pos + 1;
//         }

//         // override
//         // for loop
//         if (keys.empty()) {
//             continue;
//         }

//         // reconstruct
//         ConfigNode* curr = &result;
//         for (std::size_t k = 0; k < keys.size(); ++k) {
//             const std::string& target_k = keys[k];

//             if (target_k.empty()) {
//                 throw std::invalid_argument("Empty Key segment in: " + key);
//             }
//             if (!curr->is_map()) {
//                 throw std::invalid_argument("Cannot descend into scalar at: " + target_k);
//             }

//             auto& m = curr->as_map();
//             auto it = m.find(target_k);

//             if (it == m.end()) {
//                 throw std::out_of_range("Missing key: " + target_k);
//             }
//             std::cout << "\n check it first: " << it->first << ", second: " << it->second << "\n ";

//             curr = &it->second;

//             std::cout << "check the curr val: " << *curr << "\n";
//         }

//         // update val
//         if (!curr->is_scalar() || !val.is_scalar()) throw std::invalid_argument("value is of type scalar"); 
//         *curr = val;
//     }
//     std::cout << "\nBefor val: " << base_conf;
//     std::cout << "\nFinal val: " << result << "\n";
// }

using Scalar = std::variant<int, double, bool, std::string>;

ConfigNode apply_overrides(const ConfigNode& base_config, const std::unordered_map<std::string, ConfigNode>& overrides) {
    // init result
    ConfigNode result = base_config;
    
    // throw if empty
    if (overrides.empty()) return base_config;

    // loop through the changes
    for (const auto& [key, val]: overrides) {
        // for each change apply the changes
        std::vector<std::string> path {};
        std::cout << "\n >>>> check key in overrides: " << key << "\n";
        // split       
        std::size_t start = 0;
        while (true) {
            std::size_t pos = key.find('.', start);
            std::cout << "\ncheck Pos: " << pos << " start: " << start << "\n";
            std::cout << "\ncheck substr:" << key.substr(start, pos - start) << "\n";
            
            if (pos == std::string::npos) {
                path.emplace_back(key.substr(start));
                break;
            }

            path.emplace_back(key.substr(start, pos - start));
            start = pos + 1;
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }

        // tree walk
        ConfigNode* curr = &result;
        for (std::size_t i = 0; i < path.size(); ++i) {
            if (!curr->is_map()) throw std::invalid_argument("Val is not a MAP!");
            std::cout << "\nPATH : >>>" << path[i] << "\n";
            auto& m = curr->as_map();
            auto m_it = m.find(path[i]);

            if (m_it == m.end()) throw std::out_of_range("no such key: " + path[i]);
            std::cout << "\n second: " << m_it->second << "\n";
            curr = &m_it->second;
        }
        if (!curr->is_scalar()) std::invalid_argument("Current tree value is not Scalar!");
        if (!val.is_scalar()) std::invalid_argument("Current override value is not Scalar!");

        *curr = val;
        std::cout << "check updated: " << *curr << "\n";
    }

    return result;
}

void inc_by_val(int x) { x += 1; }
void inc_by_ref(int& x) { x += 1; }
int read_only(const int& x) { return x; }

void test_reference() {
    {
        int a = 10;
        int copy = a;
        int& ref = a;

        copy = 20;
        assert(a == 10);
        assert(copy == 20);
        assert(ref == 10);
        ref = 30; // will pass this is not a constant
        // mutating a reference will update the direct value of a
        assert(ref == 30);
        assert(a == 30);
    }
    // references never rebind
    {
        int a = 1;
        int b = 2;
        int& r = a; // cannot rebind, first binding
        assert(r == 1);

        r = b;
        assert(r == 2);
        assert(a == 2);

        r = 99;
        assert(a == 99);
        assert(&a == &r);
        assert(b == 2);
        // int* a_ptr = &a;
        // std::cout << "\ncheck addr 1: " << &a;
        // std::cout << "\ncheck addr 2: " << &r;
        // std::cout << "\ncheck addr 3: " << a_ptr;
        // std::cout << "\ncheck addr 4: " << &a_ptr << "\n ";
    }

    {
        int n = 5;
        inc_by_val(n);
        // no change, local copy made in func
        assert(n == 5);

        inc_by_ref(n);
        assert(n == 6); // incr reference to global (mutate in place)

        int res = read_only(n);
        assert(res == 6);
    }
}

struct TelemetryPoint {
    int timestamp;
    double speed;
};

void test_pointers() {
    
    {
        int a = 10;
        int* p = &a; // p holds the pointer of a
        assert(p == &a);

        std::cout << "check addr 1: " << &a << "\n "; // address of a
        std::cout << "check addr 2: " << p << "\n "; // value of p (which is address of pointer to a)
        std::cout << "check addr 3: " << &p << "\n"; // address of p
        std::cout << "check val of p: " << *p << "\n"; // dereference of addr p to get value in p
        assert(*p == 10);
        assert(*p == a);

        *p = 42;
        assert(a == 42);
        std::cout << "\nval of a now: " << a << "\n ";
        std::cout << "\n val of p now: " << *p << "\n ";
    }

    // rebind
    {
        int a = 1;
        int b = 2;
        int* p = &a;

        std::cout << "check addr p: " << p << "\n ";
        std::cout << "check addr a: " << &a << "\n ";

        p = &b;

        assert(p == &b);
        std::cout << "check addr  b: " << &b << "\n ";
        std::cout << "check addr new p: " << p << "\n ";
        assert(a == 1 && b == 2);

        *p = 99; // get value and mutate value
        std::cout << "check val of p: " << *p << "\n";
        std::cout << "check val of b: " << b << "\n ";
        assert(*p == 99); // mutate b via p
        assert(b == 99);
        assert(a == 1); // no change in a
    }
    {
        TelemetryPoint pt {100, 12.5};
        TelemetryPoint* p = &pt;
        std::cout << "Check val of p timestamp: " << p->timestamp << ", speed: " << p->speed << "\n";
        std::cout << "change val of timestamp and speed";
        p->speed = 100;
        (*p).timestamp = 150;
        std::cout << "check new val timestamp: " << p->timestamp << ", speed: " << p->speed << "\n ";
        assert(pt.timestamp == 150);
        assert(pt.speed == 100);
    }
}

void test_combinations() {
    {
        int a = 10;
        int b = 20;
        const int* p1 = &a; // pointer to const no mutate only rebind
        p1 = &b; // rebinding
        // *p1 = 99; // error
        assert(a == 10);
        assert(b == 20);
        assert(*p1 == 20);

        int* const p2 = &a; // rebinding not allowed, but mutation allowed
        std::cout << "check val bef change of p2: " << *p2 << "\n";
        std::cout << "check val bef change of a: " << a << "\n";
        *p2 = 99; // mutate p2 and 'a' via p2
        // p2 = &b; // error here, rebinding failed
        std::cout << "check val aft change of p2: " << *p2 << "\n";
        std::cout << "check val aft change of a: " << a << "\n";
        assert(a == 99);
        assert(*p2 == 99);
    }

    {
        std::cout << "\n============ section 2 ============= \n";
        int a = 5;
        int* p = &a; // ptr to 'a's address

        std::cout << "check val of a bef: " << a << "\n";
        *(&a) = 12; // dereference a pointer to a's address and mutate the val;
        std::cout << "check val of a aft: " << a << "\n";
        std::cout << "check val of p aft: " << *p << "\n";
        assert(a == 12);
        assert(*p == 12);
        std::cout << "check address of a: " << &a << "\n";
        std::cout << "check address of p: " << &p << "\n";
        std::cout << "check address of a via p 1: " << p << "\n";
        std::cout << "check address of a via p 2: " << &(*p) << "\n";

        assert(&(*p) == p); // check that address of a via p == p

        int** pp = &p; // p is already a pointer now we need to point to another pointer.
        std::cout << "pointer to pointer pp: " << pp << "\n";
        std::cout << "dereference a pointer to pointer pp: " << **pp << "\n";
        assert(**pp == 12);

        // mutation 
        **pp = 500;
        std::cout << "check PP val: " << **pp << "\n";
        std::cout << "check p val: " << *p << "\n";
        std::cout << "check a val: " << a << "\n";
    }

    {
        // modify max speed
        std::map<std::string, std::map<std::string, int>> cfg = {
            {"planner", {{"max_speed", 15}}}
        };

        

        std::map<std::string, std::map<std::string, int>>::iterator it_planner = cfg.find("planner");
        auto* planner_map = &it_planner->second; // pointer to the map of max speed

        auto it_max_speed = planner_map->find("max_speed");
        it_max_speed->second = 50;
        // int* leaf = &it_max_speed->second;
        // *leaf = 25;

        std::cout << "check val max speed: " << cfg.at("planner").at("max_speed"); 

    }
}

void swap_values(int& a, int& b) {
    int tmp = a;
    // *a_ptr = b_cp;
    // *b_ptr = a_cp;
    a = b;
    b = tmp;
}

bool safe_double_in_place(int* p) {
    if (p == nullptr) {
        return false;
    }

    *p *= 2;
    return true;
}

int* find_max_ptr(std::vector<int>& nums) {
    // return if empty
    if (nums.empty()) return nullptr;

    int* largest = &nums[0];

    for (std::size_t i = 1; i < nums.size(); ++i) {
        if (nums[i] > *largest) {
            largest = &nums[i];
        }
    }

    return largest;
}

bool update_sensor_if_found(
    std::unordered_map<std::string, double>& sensors,
    const std::string& name,
    double new_val
) {
    auto key_it = sensors.find(name);
    // not found
    if (key_it == sensors.end()) return false;

    key_it->second = new_val;
    return true;
}

struct Car {
    std::string id;
    double speed;
};

void boost_fastest(Car& a, Car& b, double delta) {
    // if same
    Car* target = &a;
    if (b.speed > a.speed) {
        target = &b;
    }

    target->speed += delta;
    return;
}

const double* find_first_above(const std::vector<double>& readings, double threshold) {
    const double* target = nullptr;
    // to ask why must const here to be able to assign the readings because its also const
    if (readings.empty()) {
        return nullptr;
    }

    for (std::size_t i = 0; i < readings.size(); ++i) {
        if (readings[i] > threshold) {
            std::cout << "\ncheck reading el: " << readings[i] << "\n";
            target = &readings[i];
            return target;
        }
    }

    return target;
}


struct Waypoint {
    int id;
    double speed_limit;
    Waypoint* next;
};

Waypoint* find_last_waypoint(Waypoint* head) {
    if (head == nullptr) return nullptr;

    Waypoint* curr = head;

    while (curr->next != nullptr) {
        curr = curr->next;
    }

    return curr;
    
    // if (head == nullptr || head->next == nullptr) {
    //     std::cout << "IS NULL!!! \n";
    //     return head;
    // }
    // std::cout << "\n Recurse check id: " << head->id << "\n";

    // return find_last_waypoint(head->next);
}

bool find_min_max_ptrs(std::vector<int>& nums, int*& out_min, int*& out_max) {
    if (nums.empty()) {
        out_min = nullptr; out_max = nullptr;
        return false;
    }

    int* smallest = &nums[0];
    int* largest = &nums[0];

    for (std::size_t i = 1; i < nums.size(); ++i) {
        std::cout << "index: " << i << ", val: " << nums[i] << ", addr: " << &nums[i] << "\n";
        if (nums[i] < *smallest) {
            smallest = &nums[i];
        }

        if (nums[i] > *largest) {
            largest = &nums[i];
        }
    }

    out_min = smallest; out_max = largest;
    std::cout << "\ncheck return smallest: " << smallest << ", largest: " << largest << "\n";
    return true;
}

std::size_t prune_low_confidence(
    std::unordered_map<std::string, double>& detections,
    double min_confidence
) {
    std::size_t total = 0;
    if (detections.empty()) {
        return total;
    }

    for (auto it = detections.begin(); it != detections.end();) {
        std::cout << "\n check iter val key: " << it->first << ", val: " << it->second << "\n";
        if (it->second < min_confidence) {
            it = detections.erase(it); // erase and advance
            total +=1 ;
        } else {
            // advance if not met
            ++it;
        }
    }

    return total;
}

struct Folder {
    int value = 0;
    std::map<std::string, Folder> children {};
};

int* resolve_value_ptr(Folder& root, const std::vector<std::string>& path) {
    Folder* curr = &root;

    if (path.empty()) return &curr->value;
    
    for (std::size_t i = 0; i < path.size(); ++i) {
        auto it = curr->children.find(path[i]);
        if (it == curr->children.end()) {
            return nullptr;
        }

        std::cout << "\n check iter val: " << it->first << "\n";
        curr = &it->second;
    }

    std::cout << "\ncheck curr: " << curr->value << "\n";

    return &curr->value;
}

class FrameCache {
private:
    std::size_t capacity_;

    using Entry = std::pair<int64_t, std::string>;
    
    // FRONT: most recent; END: least recent
    std::list<Entry> lru_list_ {};
    std::unordered_map<int64_t, std::list<Entry>::iterator> cache_map_ {};
public:
    FrameCache(std::size_t capacity)
        : capacity_{capacity} {}

void check() {
    auto& first = lru_list_.front();
    auto& last = lru_list_.back();
    std::cout << "\n check val of first[id]: " << first.first << ", first[frame]: " << first.second;
    std::cout << "\n check val of last[id]: " << last.first << ", last[frame]: " << last.second << "\n";
}

std::optional<std::string> get(int64_t frame_id) {
    // if empty
    if (lru_list_.empty()) return nullopt;
    
    // get from map
    auto m_it = cache_map_.find(frame_id);
    // not found
    if (m_it == cache_map_.end()) return nullopt;

    // found
    // auto* found_it = &m_it->second;
    // move it to the front
    lru_list_.splice(lru_list_.begin(), lru_list_, m_it->second);

    // auto item = lru_list_.front();
    // // copy
    // std::string frame = item.second;
    // return frame;
    check();
    return lru_list_.front().second; // is this already a copy?
}

void put(int64_t frame_id, std::string payload) {
    if (capacity_ == 0) return;
    // check if exist in cache_map
    auto m_it = cache_map_.find(frame_id);

    // does not exists in map cache (ADD)
    if (m_it == cache_map_.end() && lru_list_.size() < capacity_) {
        // 1. add it to lru_list (move to first as most recently used)
        // 2. add to cache map

        // 1. update lru_list
        lru_list_.push_front({frame_id, std::move(payload)});
        // get the iter
        auto it = lru_list_.begin();

        // 2. update cache map
        cache_map_.insert_or_assign(frame_id, it);
        check();
        return;
    }

    // does not exists in map cache (REMOVE + ADD)
    if (m_it == cache_map_.end() && lru_list_.size() == capacity_) {
        // 1. remote the last item from LRU list
        // 2. remove the frame from map cache
        // 3. add new payload to LRU list
        // 4. add cache map

        // 1 & 2 remove from last
        if (!lru_list_.empty()) {
            std::int64_t last_frame_id = lru_list_.back().first;
            // remove from cache
            cache_map_.erase(last_frame_id);
            // remove from lru
            lru_list_.pop_back();
        }

        // add to lru
        lru_list_.push_front({frame_id, std::move(payload)});

        // get front iter infor
        auto new_it = lru_list_.begin();

        // 4. update mapcache
        cache_map_.insert_or_assign(frame_id, new_it);
        check();
        return;
    }

    // if it exists and within capacity (Update)
    // if it exists and outside of capacity (Update)
    // 1. get the iter from the map
    // 2. update the lru cache
    
    // 1. get iter
    // auto* found_it = &m_it->second;
    // 2. search lru cache and move it to the front
    lru_list_.splice(lru_list_.begin(), lru_list_, m_it->second);
    // get first item and update
    auto& first = lru_list_.front();
    first.second = std::move(payload);
    check();
    // No map update needed after splice: On lines 975–976, std::list::splice moves the existing 
    // node in place without invalidating its iterator, so m_it->second is already equal to 
    // lru_list_.begin()—you can drop that extra insert_or_assign.
    // 3. update map
    // auto lru_it = lru_list_.begin();
    // cache_map_.insert_or_assign(frame_id, lru_it);
    return;
}  
};

void test_basic_eviction() {
    FrameCache cache(3);

    std::optional<std::string> res1 = cache.get(1001);
    std::cout << std::boolalpha;
    std::cout << "\ncheck res1: " << (res1 == nullopt) << "\n";

    cache.put(1001, "lidar_frame_1001");
    cache.put(1002, "lidar_frame_1002");
    cache.put(1003, "lidar_frame_1003");

    auto res2 = cache.get(1001);
    if (res2.has_value()) {
        std::cout << "\ncheck res2: " << *res2 << "\n";
    }

    cache.put(1004, "lidar_frame_1004");
    
}

void test_standard_pipeline() {

}

int main() 
{
    // run_sim_frame_store();

    // merge_log_channels(channels_1);

    // consolidate_safety_alerts(alert_4, gap_4);

    // detect_speed_drop_hikes(reading_3, window_3);

    // const ConfigNode base_config = {
    // {"planner", {
    //     {"safety_margin_m", 1.2},
    //     {"max_speed_ms", 15},
    //     {"mode", "urban"},
    //     {"weights", {
    //         {"jerk", 1.0},
    //         {"lane_center", 0.5}
    //         }}
    //     }},
    // {"debug_enabled", false}  
    // };

    // // unmodified
    // const ConfigNode base_snapshot = base_config;

    // std::unordered_map<std::string, ConfigNode> overrides_1 = {
    //     {"planner.weights.jerk", 2.5},
    //     {"planner.safety_margin_m", 1.8},
    //     {"planner.mode", "highwy"},
    //     {"debug_enabled", true}
    // };


    // apply_overrides(base_config, overrides_1);
    // test_reference();
    // test_pointers();
    // test_combinations();

    // int x = 3, y = 7;
    // swap_values(x, y);
    // std::cout << "\nswap 1\n";
    // std::cout << "\ncheck x: " << x << ", check y: " << y << "\n";
    // assert(x==7 && y==3);
    // std::cout << "\nswap 2\n";
    // swap_values(x, x);
    // std::cout << "\ncheck x: " << x << ", check y: " << y << "\n";
    // assert(x==7);
    // int val = 12;
    // std::nullptr_t val_2 = nullptr;
    // std::cout << std::boolalpha;
    // std::cout << "check val bef: " << val << "\n";
    // std::cout << "check val 2 bef: " << val_2 << "\n";

    // bool result = safe_double_in_place(val_2);
    // std::cout << "check result 1 of null ptr: " << result << "\n";
    // bool result_2 = safe_double_in_place(&val);
    // std::cout << "check result 2 of result: " << result_2 << ", val: " << val << "\n";

    // std::vector<int> empty_v = {};
    // int* result = find_max_ptr(empty_v);
    // std::cout << "check first result: " << result << "\n";

    // std::vector<int> v = {4, 19, 7, 12};
    // int* max_p = find_max_ptr(v);
    // std::cout << "check second result: " << *max_p << "check addr ptr: " << max_p <<"check original addr: " << &v[1] << "\n";

    // assert(result == nullptr);
    // assert(max_p != nullptr && *max_p == 19);
    // *max_p = 0;
    // std::cout << "check mutation val: " << v[1] << "\n";
    // assert(v[1] == 0);

    // std::unordered_map<std::string, double> s = {{ "lidar", 10.0 }, {"radar", 20.0}};
    // std::cout << std::boolalpha;
    // std::cout << "check bef modification: " << s.at("lidar") << "\n";
    // auto result = update_sensor_if_found(s, "lidar", 15.5);
    // std::cout << "check 1st result: " << result << ", check mod: " << s["lidar"] << "\n";

    // bool result_2 = update_sensor_if_found(s, "camera", 99.0);
    // std::cout << "check 2nd result: " << result_2 << "\n";
    // std::cout << "check size: " << s.size() << "\n";

    // assert(result == true && s.at("lidar") == 15.5);
    // assert(result_2 == false);
    // assert(s.size() == 2);

    // Car c1 {"ego", 12.0};
    // Car c2 {"lead", 18.0};
    // boost_fastest(c1, c2, 5.0);
    // c1.speed = 30.0;
    // boost_fastest(c1, c2, 2.0);

    // std::cout << "check c1 val: " << c1.speed << ", check c2 val: " << c2.speed << "\n";

    // const std::vector<double> r = {1.5, 4.2, 7.8, 9.1};
    // const double* p = find_first_above(r, 5.0);
    // std::cout << "check first p val: " << p << "\n";
    // assert(p != nullptr && *p == 7.8 && p == &r[2]);
    // assert(find_first_above(r, 10.0) == nullptr);
    // assert(find_first_above({}, 0.0) == nullptr);

    // std::cout << "\n check recursion \n";

    // Waypoint w3 {3, 10.0, nullptr};
    // Waypoint w2 {2, 20.0, &w3};
    // Waypoint w1 {1, 30.0, &w2};

    // Waypoint* tail = find_last_waypoint(&w1);
    // std::cout << "\nFinal Check tail id val: " << tail->id << ", speed: " << tail->speed_limit << "\n";

    // // mutate / assign value
    // tail->speed_limit = 500.0;
    // std::cout <<  "check new mutated val: " << tail->speed_limit << "\n";
    // assert(w3.speed_limit == 500.0);
    // Waypoint* is_null = find_last_waypoint(nullptr);
    // std::cout << "\nIs null val check: " << (is_null == nullptr) << "\n";
    // assert(find_last_waypoint(nullptr) == nullptr);

    // std::vector<int> v = {8, 2, 15, 4};
    // int* lo = nullptr;
    // int* hi = nullptr;

    // bool result = find_min_max_ptrs(v, lo, hi);
    // std::cout << std::boolalpha;
    // std::cout << "\ncheck result: " << result << "\n";
    // std::cout << "\ncheck out_min val: " << *lo << ", addr: " << lo << ", out_max val: " << *hi << ", addr: " << hi << "\n";
    // assert(lo == &v[1] && hi == &v[2]);
    // *lo = 0;
    // *hi = 100;

    // std::cout << "check mutation idx 1: " << v[1] << ", mutation idx 2: " << v[2] << "\n";
    // assert(v[1] == 0 && v[2] == 100);

    // std::vector<int> empty_v;
    // assert(!find_min_max_ptrs(empty_v, lo, hi));
    // assert(lo == nullptr && hi == nullptr);

    // std::unordered_map<std::string, double> det = {
    //     {"car", 0.9}, {"cone", 0.2}, {"ped", 0.75}, {"ghost", 0.1}
    // };
    // std::size_t removed = prune_low_confidence(det, 0.5);
    // std::cout << "\ncheck removed val: " << removed << "\n";
    // assert(removed == 2);
    // std::cout << "\ncheck remaining size: " << det.size() << "\n";
    // assert(det.size() == 2 && det.contains("car") && det.contains("ped"));

    // Folder root;
    // root.children["planner"].children["weights"].value = 10;
    // int* p = resolve_value_ptr(root, {"planner", "weights"});
    // std::cout << "\n check val of p: " << *p << "\n";
    // assert(p != nullptr && *p == 10);
    // *p = 42;
    // std::cout << "\n mutate val check: " << root.children.at("planner").children.at("weights").value << "\n";
    // assert(root.children.at("planner").children.at("weights").value == 42);
    // int* res_1 = resolve_value_ptr(root, {});
    // std::cout << "\ncheck res_1: " << *res_1 << "\n";
    // assert(res_1 == &root.value);
    // int* res_2 = resolve_value_ptr(root, {"planner", "missing"});
    // if (res_2 == nullptr) std::cout << "\nres_2 is nULL \n ";
    // assert(resolve_value_ptr(root, {"planner", "missing"}) == nullptr);
    // assert(root.children.at("planner").children.size() == 1); // no accidental insert!


    // const ConfigNode base_config = {
    //     {"planner", {
    //         {"safety_margin_m", 1.2},
    //         {"max_speed_mps", 15},
    //         {"mode", "urban"},
    //         {"weights", {
    //             {"jerk", 1.0},
    //             {"lane_center", 0.5}
    //         }}
    //     }},
    //     {"debug_enabled", false}
    // };

    // const ConfigNode base_snapshot = base_config;

    // std::unordered_map<std::string, ConfigNode> overrides_1 = {
    //     {"planner.weights.jerk", 2.5},
    //     {"planner.safety_margin_m", 1.8},
    //     {"planner.mode", "highway"},
    //     {"debug_enabled", true}
    // };
    // const ConfigNode expected_1 = {
    //     {"planner", {
    //         {"safety_margin_m", 1.8},
    //         {"max_speed_mps", 15},
    //         {"mode", "highway"},
    //         {"weights", {
    //             {"jerk", 2.5},
    //             {"lane_center", 0.5}
    //         }}
    //     }},
    //     {"debug_enabled", true}
    // };
    // ConfigNode res_1 = apply_overrides(base_config, overrides_1);
    // assert(res_1 == expected_1);

    // test_basic_eviction();
    // run_set_7();
    run_set_8();
}