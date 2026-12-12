#include "marshal.hpp"
#include "json.hpp"

#include <cmath>
#include <limits>
#include <stdexcept>
#include <string>

// You are encouraged to write additional functions to use
// as you are implementing the two above.

namespace {

// looks up required key in JSON object
json::Data const& required(
    json::Object const& object,
    std::string const& key
) {
    auto it = object.find(key);

    if (it == object.end()) {
        throw std::runtime_error(
            "Missing required key: " + key
        );
    }

    return it->second;
}


// checks that JSON number is valid C++ int
int readInt(json::Data const& data, std::string const& name) {

    if (!json::is<json::Number>(data)) {
        throw std::runtime_error(
            name + " must be a number"
        );
    }

    double value = json::as<json::Number>(data);

    if (!std::isfinite(value) ||
        std::trunc(value) != value ||
        value < std::numeric_limits<int>::min() ||
        value > std::numeric_limits<int>::max()) {

        throw std::runtime_error(
            name + " must be an integer that fits in an int"
        );
    }

    return static_cast<int>(value);
}


// reads string from JSON data
std::string readString(
    json::Data const& data,
    std::string const& name
) {
    if (!json::is<json::String>(data)) {
        throw std::runtime_error(
            name + " must be a string"
        );
    }

    return json::as<json::String>(data);
}


// Reads boolean from JSON data
bool readBool(
    json::Data const& data,
    std::string const& name
) {
    if (!json::is<json::Boolean>(data)) {
        throw std::runtime_error(
            name + " must be a boolean"
        );
    }

    return json::as<json::Boolean>(data);
}


// converts Task into JSON object
json::Data marshalTask(Task const& task) {

    json::Array tags;

    for (std::string const& tag : task.tags) {
        tags.emplace_back(tag);
    }

    json::Object object;

    object["id"] = task.id;
    object["title"] = task.title;
    object["done"] = task.done;
    object["tags"] = std::move(tags);

    if (task.completed.has_value()) {
        object["completed"] = *task.completed;
    }
    else {
        object["completed"] = json::null;
    }

    return object;
}


// converts JSON object into Task
Task unmarshalTask(json::Data const& data) {

    if (!json::is<json::Object>(data)) {
        throw std::runtime_error(
            "Each task must be a JSON object"
        );
    }

    json::Object const& object =
        json::as<json::Object>(data);

    Task task;

    task.id = readInt(
        required(object, "id"),
        "Task id"
    );

    task.title = readString(
        required(object, "title"),
        "Task title"
    );

    task.done = readBool(
        required(object, "done"),
        "Task done"
    );

    // read tags array
    json::Data const& tagsData =
        required(object, "tags");

    if (!json::is<json::Array>(tagsData)) {
        throw std::runtime_error(
            "Task tags must be an array"
        );
    }

    json::Array const& tags =
        json::as<json::Array>(tagsData);

    for (json::Data const& tag : tags) {
        task.tags.push_back(
            readString(tag, "Task tag")
        );
    }

    // completed field may be either a string or null
    json::Data const& completedData =
        required(object, "completed");

    if (json::is<json::Null>(completedData)) {
        task.completed = std::nullopt;
    }
    else if (json::is<json::String>(completedData)) {
        task.completed =
            json::as<json::String>(completedData);
    }
    else {
        throw std::runtime_error(
            "Task completed must be a string or null"
        );
    }

    return task;
}

} // anonymous namespace


// These are the only two functions exported by this module:
// Constructs JSON Data object corresponding to TodoList.
json::Data marshal(TodoList const& list) {

    json::Array tasks;

    for (Task const& task : list.tasks) {
        tasks.push_back(marshalTask(task));
    }

    json::Object object;

    object["nextId"] = list.nextId;
    object["tasks"] = std::move(tasks);

    return object;
}


// Constructs TodoList corresponding to JSON Data.  Throws std::runtime_error if the JSON Data does
// not correctly describe a to-do list.
TodoList unmarshal(json::Data const& data) {

    if (!json::is<json::Object>(data)) {
        throw std::runtime_error(
            "To-do list must be a JSON object"
        );
    }

    json::Object const& object =
        json::as<json::Object>(data);

    TodoList list;

    list.nextId = readInt(
        required(object, "nextId"),
        "nextId"
    );

    // read tasks array
    json::Data const& tasksData =
        required(object, "tasks");

    if (!json::is<json::Array>(tasksData)) {
        throw std::runtime_error(
            "tasks must be an array"
        );
    }

    json::Array const& tasks =
        json::as<json::Array>(tasksData);

    for (json::Data const& taskData : tasks) {
        list.tasks.push_back(
            unmarshalTask(taskData)
        );
    }

    return list;
}
