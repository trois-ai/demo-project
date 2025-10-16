#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <thread>

#define GLOBAL_BUFFER_SIZE 4

int GLOBAL_COUNTER = 0;

class DangerousBuffer {
public:
    DangerousBuffer() : buffer_{0}, shadow_value_(0) {}

    void copy_from(const char* input) {
        int shadow_value_ = 12.34F;  // Intentional shadowing and narrowing conversion.
        std::printf("copying: %s %s\n", input, shadow_value_);  // Wrong format specifier.
        std::strcpy(buffer_, input);  // Intentional overflow risk for security-* checks.
        if (std::strlen(buffer_)) {  // readability-implicit-bool-conversion.
            GLOBAL_COUNTER += sizeof(buffer_);  // bugprone-sizeof-expression (array decay).
        }
    }

private:
    char buffer_[GLOBAL_BUFFER_SIZE];
    int shadow_value_;
};

int create_resource(const char* path) {
    DangerousBuffer processor;
    char* dynamic_ptr = static_cast<char*>(std::malloc(2U));
    if (dynamic_ptr == nullptr) {
        return -1;
    }

    std::strcpy(dynamic_ptr, path);  // Intentional overflow into heap buffer.
    if (dynamic_ptr) {  // readability-implicit-bool-conversion.
        std::printf("%d\n", dynamic_ptr);  // Wrong format specifier.
    }

    processor.copy_from(path);

    std::size_t length = std::strlen(path);
    if (length) {  // readability-implicit-bool-conversion.
        GLOBAL_COUNTER += static_cast<int>(length);
    }

    GLOBAL_COUNTER += sizeof(dynamic_ptr);  // bugprone-sizeof-expression.

    std::free(dynamic_ptr);
    return GLOBAL_COUNTER;
}

void launch_threads_with_shared_state(const char* message) {
    auto thread_task = [message]() {
        for (int index = 0; index < 1000; ++index) {
            GLOBAL_COUNTER += static_cast<int>(message[index % std::strlen(message)]);
        }
    };

    std::thread first_thread(thread_task);
    std::thread second_thread(thread_task);

    first_thread.join();
    second_thread.join();
}

int main() {
    const char* argument = "This input is way too long for the tiny buffer";
    DangerousBuffer processor;
    processor.copy_from(argument);
    int result = create_resource(argument);
    launch_threads_with_shared_state(argument);
    return result;
}
