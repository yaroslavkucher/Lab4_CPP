#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <random>

/**
 * @brief Generates a file with random operations based on given weights.
 * @param filename The name of the file to create.
 * @param weights A vector of probabilities for [read 0, write 0, read 1, write 1, string].
 * @param num_operations Total number of operations to write to the file.
 */
void generate_file(const std::string& filename, const std::vector<double>& weights, int num_operations) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Couldn't open file " << filename << std::endl;
        return;
    }

    std::random_device rd;
    std::mt19937 gen(rd());
    std::discrete_distribution<> dist(weights.begin(), weights.end());

    std::vector<std::string> ops = { "read 0", "write 0 1", "read 1", "write 1 1", "string" };

    for (int i = 0; i < num_operations; ++i) {
        file << ops[dist(gen)] << "\n";
    }
}

/**
 * @brief Generates sets of files for multiple threads.
 * @param prefix "a", "b", or "c"
 * @param weights The probability weights for operations.
 * @param num_threads Number of files to generate (1, 2, or 3).
 * @param num_ops_per_file Operations per file.
 */
void generate_all_files(const std::string& prefix, const std::vector<double>& weights, int num_threads, int num_ops_per_file) {
    for (int i = 0; i < num_threads; ++i) {
        std::string filename = prefix + "_" + std::to_string(i) + ".txt";
        std::cout << "  -> " << filename << std::endl;
        generate_file(filename, weights, num_ops_per_file);
    }
}

int main() {
    std::cout << "Generating operation files..." << std::endl;

    const int OPS_PER_FILE = 200000;
    const int MAX_THREADS = 3;

    // Scenario A (Variant 2): {R0: 40%, W0: 5%, R1: 5%, W1: 5%, S: 45%}
    std::cout << "Scenario A (Variant 2):" << std::endl;
    std::vector<double> weights_a = { 0.40, 0.05, 0.05, 0.05, 0.45 };
    generate_all_files("a", weights_a, MAX_THREADS, OPS_PER_FILE);

    // Scenario B (Uniform): {R0: 20%, W0: 20%, R1: 20%, W1: 20%, S: 20%}
    std::cout << "Scenario B (Uniform):" << std::endl;
    std::vector<double> weights_b = { 0.20, 0.20, 0.20, 0.20, 0.20 };
    generate_all_files("b", weights_b, MAX_THREADS, OPS_PER_FILE);

    // Scenario C (Anti-Pattern): {R0: 10%, W0: 40%, R1: 10%, W1: 30%, S: 10%}
    std::cout << "Scenario C (Anti-Pattern):" << std::endl;
    std::vector<double> weights_c = { 0.10, 0.40, 0.10, 0.30, 0.10 };
    generate_all_files("c", weights_c, MAX_THREADS, OPS_PER_FILE);

    std::cout << "File generation is complete." << std::endl;

    return 0;
}