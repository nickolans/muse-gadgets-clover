// The SDK includes these hooks in its control session and owns each queued reply.
static constexpr char kUptimeCommand[] = "clover.uptime";

static void clover_register_commands(cJSON *commands) {
    add_command(commands, kUptimeCommand,
                "Read the number of whole seconds since Clover last booted.",
                nullptr, nullptr);
}

static bool clover_invoke(const char *command, cJSON *,
                         noise_ctrl_session_generation_t generation,
                         const char *request_id) {
    if (strcmp(command, kUptimeCommand) != 0) {
        return false;
    }

    const int64_t uptime_seconds = esp_timer_get_time() / 1000000;
    cJSON *result = cJSON_CreateObject();
    cJSON *payload = cJSON_AddObjectToObject(result, "payload");
    if (!payload || !cJSON_AddNumberToObject(payload, "uptime_seconds", uptime_seconds) ||
        !cJSON_AddBoolToObject(result, "ok", true)) {
        cJSON_Delete(result);
        result = cJSON_Parse(R"({"ok":false,"error":{"message":"Could not allocate the uptime reply"}})");
    }
    if (result) {
        queue_result(generation, request_id, result);
    }
    return true;
}

#define PRODUCT_CONTROL_INVOKE clover_invoke
