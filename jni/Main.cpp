#include <android/log.h>
#include <unistd.h>
#include <thread>
#include <limits>
#include <string>
#include <ctime>
#include <sstream>
#include <iomanip>
#include <vector>

#include <xdl.h>
#include <KittyUtils.h>
#include <KittyMemory.h>
#include <Il2Cpp.h>
#include <SubstrateHook.h>
#include <CydiaSubstrate.h>
#include "Struct/Gui.hpp"
#include <Struct/main.h>
#include "fonts/FontAwesome6_solid.h"
#include "ImGui/Toggle.h"

void hack_thread();

// Correct entry point for a standard native library
JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM *vm, void *reserved) {
    // Store the JavaVM pointer
    jvm = vm;

    // Start the main hack thread
    std::thread(hack_thread).detach();

    return JNI_VERSION_1_6;
}


//========BYPASS========\\

void SetDarkGrayTheme() {
    ImGuiStyle* style = &ImGui::GetStyle();
    ImVec4* colors = style->Colors;

    colors[ImGuiCol_Text] = ImVec4(1.000f, 1.000f, 1.000f, 1.000f);
    colors[ImGuiCol_TextDisabled] = ImVec4(0.500f, 0.500f, 0.500f, 1.000f);
    colors[ImGuiCol_WindowBg] = ImVec4(0.180f, 0.180f, 0.180f, 1.000f);
    colors[ImGuiCol_ChildBg] = ImVec4(0.280f, 0.280f, 0.280f, 0.000f);
    colors[ImGuiCol_PopupBg] = ImVec4(0.313f, 0.313f, 0.313f, 1.000f);
    colors[ImGuiCol_Border] = ImVec4(0.266f, 0.266f, 0.266f, 1.000f);
    colors[ImGuiCol_BorderShadow] = ImVec4(0.000f, 0.000f, 0.000f, 0.000f);
    colors[ImGuiCol_FrameBg] = ImVec4(0.160f, 0.160f, 0.160f, 1.000f);
    colors[ImGuiCol_FrameBgHovered] = ImVec4(0.200f, 0.200f, 0.200f, 1.000f);
    colors[ImGuiCol_FrameBgActive] = ImVec4(0.280f, 0.280f, 0.280f, 1.000f);
    colors[ImGuiCol_TitleBg] = ImVec4(0.148f, 0.148f, 0.148f, 1.000f);
    colors[ImGuiCol_TitleBgActive] = ImVec4(0.148f, 0.148f, 0.148f, 1.000f);
    colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.148f, 0.148f, 0.148f, 1.000f);
    colors[ImGuiCol_MenuBarBg] = ImVec4(0.195f, 0.195f, 0.195f, 1.000f);
    colors[ImGuiCol_ScrollbarBg] = ImVec4(0.160f, 0.160f, 0.160f, 1.000f);
    colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.277f, 0.277f, 0.277f, 1.000f);
    colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.300f, 0.300f, 0.300f, 1.000f);
    colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(1.000f, 0.391f, 0.000f, 1.000f);
    colors[ImGuiCol_CheckMark] = ImVec4(1.000f, 1.000f, 1.000f, 1.000f);
    colors[ImGuiCol_SliderGrab] = ImVec4(0.391f, 0.391f, 0.391f, 1.000f);
    colors[ImGuiCol_SliderGrabActive] = ImVec4(1.000f, 0.391f, 0.000f, 1.000f);
    colors[ImGuiCol_Button] = ImVec4(1.000f, 1.000f, 1.000f, 0.000f);
    colors[ImGuiCol_ButtonHovered] = ImVec4(1.000f, 1.000f, 1.000f, 0.156f);
    colors[ImGuiCol_ButtonActive] = ImVec4(1.000f, 1.000f, 1.000f, 0.391f);
    colors[ImGuiCol_Header] = ImVec4(0.313f, 0.313f, 0.313f, 1.000f);
    colors[ImGuiCol_HeaderHovered] = ImVec4(0.469f, 0.469f, 0.469f, 1.000f);
    colors[ImGuiCol_HeaderActive] = ImVec4(0.469f, 0.469f, 0.469f, 1.000f);
    colors[ImGuiCol_Separator] = colors[ImGuiCol_Border];
    colors[ImGuiCol_SeparatorHovered] = ImVec4(0.391f, 0.391f, 0.391f, 1.000f);
    colors[ImGuiCol_SeparatorActive] = ImVec4(1.000f, 0.391f, 0.000f, 1.000f);
    colors[ImGuiCol_ResizeGrip] = ImVec4(1.000f, 1.000f, 1.000f, 0.250f);
    colors[ImGuiCol_ResizeGripHovered] = ImVec4(1.000f, 1.000f, 1.000f, 0.670f);
    colors[ImGuiCol_ResizeGripActive] = ImVec4(1.000f, 0.391f, 0.000f, 1.000f);
    colors[ImGuiCol_Tab] = ImVec4(0.098f, 0.098f, 0.098f, 1.000f);
    colors[ImGuiCol_TabHovered] = ImVec4(0.352f, 0.352f, 0.352f, 1.000f);
    colors[ImGuiCol_TabActive] = ImVec4(0.195f, 0.195f, 0.195f, 1.000f);
    colors[ImGuiCol_TabUnfocused] = ImVec4(0.098f, 0.098f, 0.098f, 1.000f);
    colors[ImGuiCol_TabUnfocusedActive] = ImVec4(0.195f, 0.195f, 0.195f, 1.000f);
    colors[ImGuiCol_PlotLines] = ImVec4(0.469f, 0.469f, 0.469f, 1.000f);
    colors[ImGuiCol_PlotLinesHovered] = ImVec4(1.000f, 0.391f, 0.000f, 1.000f);
    colors[ImGuiCol_PlotHistogram] = ImVec4(0.586f, 0.586f, 0.586f, 1.000f);
    colors[ImGuiCol_PlotHistogramHovered] = ImVec4(1.000f, 0.391f, 0.000f, 1.000f);
    colors[ImGuiCol_TextSelectedBg] = ImVec4(1.000f, 1.000f, 1.000f, 0.156f);
    colors[ImGuiCol_DragDropTarget] = ImVec4(1.000f, 0.391f, 0.000f, 1.000f);
    colors[ImGuiCol_NavHighlight] = ImVec4(1.000f, 0.391f, 0.000f, 1.000f);
    colors[ImGuiCol_NavWindowingHighlight] = ImVec4(1.000f, 0.391f, 0.000f, 1.000f);
    colors[ImGuiCol_NavWindowingDimBg] = ImVec4(0.000f, 0.000f, 0.000f, 0.586f);
    colors[ImGuiCol_ModalWindowDimBg] = ImVec4(0.000f, 0.000f, 0.000f, 0.586f);

    style->ChildRounding = 4.0f;
    style->FrameBorderSize = 1.0f;
    style->FrameRounding = 2.0f;
    style->GrabMinSize = 7.0f;
    style->PopupRounding = 2.0f;
    style->ScrollbarRounding = 12.0f;
    style->ScrollbarSize = 13.0f;
    style->TabBorderSize = 1.0f;
    style->TabRounding = 0.0f;
    style->WindowRounding = 4.0f;
}


void(*Bypass1)(void* _this);
void _Bypass1(void* _this) {
    return;
}

void(*Bypass2)(void* _this);
void _Bypass2(void* _this) {
    return;
}

// ========================= \\

uintptr_t il2cpp_base = 0;
void *getRealAddr(ulong offset) {
    return reinterpret_cast<void*>(il2cpp_base + offset);
};

namespace Settings {
    static int Tab = 1;
}

bool clearMousePos = true;
bool initImGui = false;
bool isLoggedIn = false; // Add this line to track login state

// User information structure
struct UserInfo {
    std::string username;
    std::string createdBy;
    std::string expiry;
    std::string deviceType;
    std::string hwid;
    std::string hwid2; // Second HWID for double devices
    std::string recordId;
    std::string accountType;
    std::string creatorAccountType; // Store creator's account type
};

UserInfo currentUserInfo;

// AIRTABLE SERVER-BASED AUTHENTICATION SYSTEM USING JNI
const std::string AIRTABLE_TOKEN = "pat4gvRoA8gPAI4Wz.8ce9f7894a41c341e0c825838acda4962a056d22e0cac8111ed52c3f8f488fe6";
const std::string AIRTABLE_BASE_URL = "https://api.airtable.com/v0/appyns7Hg147GniSq/tbls64uNeAgvXrZge";

// JNI-based HTTP request function
std::string makeHttpRequest(const std::string& url, const std::string& authToken) {
    if (!jvm) return "";
    
    JNIEnv* env = nullptr;
    jvm->AttachCurrentThread(&env, nullptr);
    if (!env) return "";
    
    try {
        // Get URL class
        jclass urlClass = env->FindClass("java/net/URL");
        if (!urlClass) {
            jvm->DetachCurrentThread();
            return "";
        }
        
        // Create URL object
        jmethodID urlConstructor = env->GetMethodID(urlClass, "<init>", "(Ljava/lang/String;)V");
        jstring jUrl = env->NewStringUTF(url.c_str());
        jobject urlObject = env->NewObject(urlClass, urlConstructor, jUrl);
        
        // Open connection
        jmethodID openConnectionMethod = env->GetMethodID(urlClass, "openConnection", "()Ljava/net/URLConnection;");
        jobject connection = env->CallObjectMethod(urlObject, openConnectionMethod);
        
        // Cast to HttpURLConnection
        jclass httpConnectionClass = env->FindClass("java/net/HttpURLConnection");
        
        // Set request method to GET
        jmethodID setRequestMethodMethod = env->GetMethodID(httpConnectionClass, "setRequestMethod", "(Ljava/lang/String;)V");
        jstring getMethod = env->NewStringUTF("GET");
        env->CallVoidMethod(connection, setRequestMethodMethod, getMethod);
        
        // Set Authorization header
        jmethodID setRequestPropertyMethod = env->GetMethodID(httpConnectionClass, "setRequestProperty", "(Ljava/lang/String;Ljava/lang/String;)V");
        jstring authHeaderName = env->NewStringUTF("Authorization");
        std::string authHeaderValue = "Bearer " + authToken;
        jstring authHeaderVal = env->NewStringUTF(authHeaderValue.c_str());
        env->CallVoidMethod(connection, setRequestPropertyMethod, authHeaderName, authHeaderVal);
        
        // Set Content-Type header
        jstring contentTypeHeader = env->NewStringUTF("Content-Type");
        jstring contentTypeValue = env->NewStringUTF("application/json");
        env->CallVoidMethod(connection, setRequestPropertyMethod, contentTypeHeader, contentTypeValue);
        
        // Get response code
        jmethodID getResponseCodeMethod = env->GetMethodID(httpConnectionClass, "getResponseCode", "()I");
        jint responseCode = env->CallIntMethod(connection, getResponseCodeMethod);
        
        if (responseCode != 200) {
            LOGD("HTTP request failed with code: %d", responseCode);
            jvm->DetachCurrentThread();
            return "";
        }
        
        // Get input stream
        jmethodID getInputStreamMethod = env->GetMethodID(httpConnectionClass, "getInputStream", "()Ljava/io/InputStream;");
        jobject inputStream = env->CallObjectMethod(connection, getInputStreamMethod);
        
        // Read response
        jclass inputStreamClass = env->FindClass("java/io/InputStream");
        jmethodID readMethod = env->GetMethodID(inputStreamClass, "read", "([B)I");
        
        std::string response = "";
        jbyteArray buffer = env->NewByteArray(1024);
        jint bytesRead;
        
        while ((bytesRead = env->CallIntMethod(inputStream, readMethod, buffer)) > 0) {
            jbyte* bytes = env->GetByteArrayElements(buffer, nullptr);
            response.append(reinterpret_cast<char*>(bytes), bytesRead);
            env->ReleaseByteArrayElements(buffer, bytes, JNI_ABORT);
        }
        
        // Close input stream
        jmethodID closeMethod = env->GetMethodID(inputStreamClass, "close", "()V");
        env->CallVoidMethod(inputStream, closeMethod);
        
        // Disconnect
        jmethodID disconnectMethod = env->GetMethodID(httpConnectionClass, "disconnect", "()V");
        env->CallVoidMethod(connection, disconnectMethod);
        
        jvm->DetachCurrentThread();
        return response;
        
    } catch (...) {
        LOGD("Exception in HTTP request");
        jvm->DetachCurrentThread();
        return "";
    }
}

// Generate secure device HWID with multiple identifiers
std::string generateHWID() {
    if (!jvm) return "";
    
    JNIEnv* env = nullptr;
    jvm->AttachCurrentThread(&env, nullptr);
    if (!env) return "";
    
    try {
        std::string hwid = "";
        
        // Get Build class for hardware info
        jclass buildClass = env->FindClass("android/os/Build");
        if (buildClass) {
            // Get multiple hardware identifiers
            jfieldID serialField = env->GetStaticFieldID(buildClass, "SERIAL", "Ljava/lang/String;");
            jfieldID modelField = env->GetStaticFieldID(buildClass, "MODEL", "Ljava/lang/String;");
            jfieldID manufacturerField = env->GetStaticFieldID(buildClass, "MANUFACTURER", "Ljava/lang/String;");
            jfieldID boardField = env->GetStaticFieldID(buildClass, "BOARD", "Ljava/lang/String;");
            jfieldID brandField = env->GetStaticFieldID(buildClass, "BRAND", "Ljava/lang/String;");
            jfieldID deviceField = env->GetStaticFieldID(buildClass, "DEVICE", "Ljava/lang/String;");
            jfieldID hardwareField = env->GetStaticFieldID(buildClass, "HARDWARE", "Ljava/lang/String;");
            jfieldID productField = env->GetStaticFieldID(buildClass, "PRODUCT", "Ljava/lang/String;");
            
            jstring serialStr = (jstring)env->GetStaticObjectField(buildClass, serialField);
            jstring modelStr = (jstring)env->GetStaticObjectField(buildClass, modelField);
            jstring manufacturerStr = (jstring)env->GetStaticObjectField(buildClass, manufacturerField);
            jstring boardStr = (jstring)env->GetStaticObjectField(buildClass, boardField);
            jstring brandStr = (jstring)env->GetStaticObjectField(buildClass, brandField);
            jstring deviceStr = (jstring)env->GetStaticObjectField(buildClass, deviceField);
            jstring hardwareStr = (jstring)env->GetStaticObjectField(buildClass, hardwareField);
            jstring productStr = (jstring)env->GetStaticObjectField(buildClass, productField);
            
            const char* serial = env->GetStringUTFChars(serialStr, 0);
            const char* model = env->GetStringUTFChars(modelStr, 0);
            const char* manufacturer = env->GetStringUTFChars(manufacturerStr, 0);
            const char* board = env->GetStringUTFChars(boardStr, 0);
            const char* brand = env->GetStringUTFChars(brandStr, 0);
            const char* device = env->GetStringUTFChars(deviceStr, 0);
            const char* hardware = env->GetStringUTFChars(hardwareStr, 0);
            const char* product = env->GetStringUTFChars(productStr, 0);
            
            // Create comprehensive HWID
            hwid = std::string(manufacturer) + "|" + std::string(brand) + "|" + 
                   std::string(model) + "|" + std::string(device) + "|" + 
                   std::string(board) + "|" + std::string(hardware) + "|" + 
                   std::string(product) + "|" + std::string(serial);
            
            env->ReleaseStringUTFChars(serialStr, serial);
            env->ReleaseStringUTFChars(modelStr, model);
            env->ReleaseStringUTFChars(manufacturerStr, manufacturer);
            env->ReleaseStringUTFChars(boardStr, board);
            env->ReleaseStringUTFChars(brandStr, brand);
            env->ReleaseStringUTFChars(deviceStr, device);
            env->ReleaseStringUTFChars(hardwareStr, hardware);
            env->ReleaseStringUTFChars(productStr, product);
        }
        
        // Get additional system identifiers
        jclass systemClass = env->FindClass("android/provider/Settings$Secure");
        if (systemClass) {
            // Get Android ID
            jmethodID getStringMethod = env->GetStaticMethodID(systemClass, "getString", 
                "(Landroid/content/ContentResolver;Ljava/lang/String;)Ljava/lang/String;");
            
            // Get content resolver
            jclass activityThreadClass = env->FindClass("android/app/ActivityThread");
            jmethodID currentApplicationMethod = env->GetStaticMethodID(activityThreadClass, 
                "currentApplication", "()Landroid/app/Application;");
            jobject application = env->CallStaticObjectMethod(activityThreadClass, currentApplicationMethod);
            
            if (application) {
                jclass contextClass = env->FindClass("android/content/Context");
                jmethodID getContentResolverMethod = env->GetMethodID(contextClass, 
                    "getContentResolver", "()Landroid/content/ContentResolver;");
                jobject contentResolver = env->CallObjectMethod(application, getContentResolverMethod);
                
                if (contentResolver) {
                    jstring androidIdKey = env->NewStringUTF("android_id");
                    jstring androidIdStr = (jstring)env->CallStaticObjectMethod(systemClass, 
                        getStringMethod, contentResolver, androidIdKey);
                    
                    if (androidIdStr) {
                        const char* androidId = env->GetStringUTFChars(androidIdStr, 0);
                        hwid += "|" + std::string(androidId);
                        env->ReleaseStringUTFChars(androidIdStr, androidId);
                    }
                }
            }
        }
        
        jvm->DetachCurrentThread();
        
        // Create hash of the combined string for shorter HWID
        std::hash<std::string> hasher;
        size_t hashValue = hasher(hwid);
        
        std::stringstream ss;
        ss << std::hex << hashValue;
        return "ARMODS_" + ss.str();
        
    } catch (...) {
        LOGD("Exception generating HWID");
        jvm->DetachCurrentThread();
        return "";
    }
}

// Update HWID in Airtable (supports single and double device with separate fields)
bool updateHWIDInAirtable(const std::string& recordId, const std::string& hwid, const std::string& deviceType, const std::string& field = "HWID") {
    if (!jvm) return false;
    
    JNIEnv* env = nullptr;
    if (jvm->AttachCurrentThread(&env, nullptr) != JNI_OK) {
        return false;
    }
    
    try {
        // Construct PATCH URL
        std::string url = AIRTABLE_BASE_URL + "/" + recordId;
        
        // Create JSON payload for the specified field
        std::string jsonPayload = "{\"fields\":{\"" + field + "\":\"" + hwid + "\"}}";
        
        // Get URL class
        jclass urlClass = env->FindClass("java/net/URL");
        jmethodID urlConstructor = env->GetMethodID(urlClass, "<init>", "(Ljava/lang/String;)V");
        jstring jUrl = env->NewStringUTF(url.c_str());
        jobject urlObject = env->NewObject(urlClass, urlConstructor, jUrl);
        
        // Open connection
        jmethodID openConnectionMethod = env->GetMethodID(urlClass, "openConnection", "()Ljava/net/URLConnection;");
        jobject connection = env->CallObjectMethod(urlObject, openConnectionMethod);
        
        // Cast to HttpURLConnection
        jclass httpConnectionClass = env->FindClass("java/net/HttpURLConnection");
        
        // Set request method to PATCH
        jmethodID setRequestMethodMethod = env->GetMethodID(httpConnectionClass, "setRequestMethod", "(Ljava/lang/String;)V");
        jstring patchMethod = env->NewStringUTF("PATCH");
        env->CallVoidMethod(connection, setRequestMethodMethod, patchMethod);
        
        // Set headers
        jmethodID setRequestPropertyMethod = env->GetMethodID(httpConnectionClass, "setRequestProperty", "(Ljava/lang/String;Ljava/lang/String;)V");
        
        jstring authHeaderName = env->NewStringUTF("Authorization");
        std::string authHeaderValue = "Bearer " + AIRTABLE_TOKEN;
        jstring authHeaderVal = env->NewStringUTF(authHeaderValue.c_str());
        env->CallVoidMethod(connection, setRequestPropertyMethod, authHeaderName, authHeaderVal);
        
        jstring contentTypeHeader = env->NewStringUTF("Content-Type");
        jstring contentTypeValue = env->NewStringUTF("application/json");
        env->CallVoidMethod(connection, setRequestPropertyMethod, contentTypeHeader, contentTypeValue);
        
        // Enable output
        jmethodID setDoOutputMethod = env->GetMethodID(httpConnectionClass, "setDoOutput", "(Z)V");
        env->CallVoidMethod(connection, setDoOutputMethod, JNI_TRUE);
        
        // Write JSON payload
        jmethodID getOutputStreamMethod = env->GetMethodID(httpConnectionClass, "getOutputStream", "()Ljava/io/OutputStream;");
        jobject outputStream = env->CallObjectMethod(connection, getOutputStreamMethod);
        
        jclass outputStreamClass = env->FindClass("java/io/OutputStream");
        jmethodID writeMethod = env->GetMethodID(outputStreamClass, "write", "([B)V");
        
        jbyteArray jsonBytes = env->NewByteArray(jsonPayload.length());
        env->SetByteArrayRegion(jsonBytes, 0, jsonPayload.length(), (jbyte*)jsonPayload.c_str());
        env->CallVoidMethod(outputStream, writeMethod, jsonBytes);
        
        jmethodID flushMethod = env->GetMethodID(outputStreamClass, "flush", "()V");
        env->CallVoidMethod(outputStream, flushMethod);
        
        // Get response code
        jmethodID getResponseCodeMethod = env->GetMethodID(httpConnectionClass, "getResponseCode", "()I");
        jint responseCode = env->CallIntMethod(connection, getResponseCodeMethod);
        
        jvm->DetachCurrentThread();
        return responseCode == 200;
        
    } catch (...) {
        LOGD("Exception updating HWID");
        jvm->DetachCurrentThread();
        return false;
    }
}

// Enhanced JSON parser for Airtable response with full user info
bool parseAirtableResponse(const std::string& jsonResponse, const std::string& username, const std::string& password) {
    // Look for records array
    size_t recordsPos = jsonResponse.find("\"records\":");
    if (recordsPos == std::string::npos) {
        LOGD("No records found in response");
        return false;
    }
    
    // Look for username field
    size_t usernamePos = jsonResponse.find("\"Username\":\"" + username + "\"");
    if (usernamePos == std::string::npos) {
        LOGD("Username not found in response");
        return false;
    }
    
    // Look for password field after username
    size_t passwordSearchStart = usernamePos;
    size_t passwordPos = jsonResponse.find("\"Password\":\"" + password + "\"", passwordSearchStart);
    if (passwordPos == std::string::npos) {
        LOGD("Password not found or incorrect");
        return false;
    }
    
    // Extract record ID
    size_t idPos = jsonResponse.find("\"id\":\"", 0);
    if (idPos != std::string::npos) {
        size_t idStart = idPos + 6;
        size_t idEnd = jsonResponse.find("\"", idStart);
        if (idEnd != std::string::npos) {
            currentUserInfo.recordId = jsonResponse.substr(idStart, idEnd - idStart);
        }
    }
    
    // Extract CreatedBy (creator username)
    size_t createdByPos = jsonResponse.find("\"CreatedBy\":", passwordSearchStart);
    if (createdByPos != std::string::npos) {
        size_t createdByStart = jsonResponse.find("\"", createdByPos + 12);
        size_t createdByEnd = jsonResponse.find("\"", createdByStart + 1);
        if (createdByStart != std::string::npos && createdByEnd != std::string::npos) {
            currentUserInfo.createdBy = jsonResponse.substr(createdByStart + 1, createdByEnd - createdByStart - 1);
            
            // Query creator's AccountType by making another API call
            std::string creatorQuery = AIRTABLE_BASE_URL + "?filterByFormula={Username}='" + currentUserInfo.createdBy + "'";
            std::string creatorResponse = makeHttpRequest(creatorQuery, AIRTABLE_TOKEN);
            
            // Extract creator's AccountType
            size_t creatorAccountTypePos = creatorResponse.find("\"AccountType\":");
            if (creatorAccountTypePos != std::string::npos) {
                size_t creatorAccountTypeStart = creatorResponse.find("\"", creatorAccountTypePos + 14);
                size_t creatorAccountTypeEnd = creatorResponse.find("\"", creatorAccountTypeStart + 1);
                if (creatorAccountTypeStart != std::string::npos && creatorAccountTypeEnd != std::string::npos) {
                    currentUserInfo.creatorAccountType = creatorResponse.substr(creatorAccountTypeStart + 1, creatorAccountTypeEnd - creatorAccountTypeStart - 1);
                }
            }
        }
    }
    
    // Extract Expiry with better parsing
    size_t expiryPos = jsonResponse.find("\"Expiry\":", passwordSearchStart);
    if (expiryPos != std::string::npos) {
        // Look for the value after the colon
        size_t colonPos = expiryPos + 9; // Skip "Expiry":
        size_t valueStart = jsonResponse.find_first_not_of(" \t", colonPos);
        
        if (valueStart != std::string::npos) {
            if (jsonResponse[valueStart] == '"') {
                // String value
                size_t expiryStart = valueStart + 1;
                size_t expiryEnd = jsonResponse.find('"', expiryStart);
                if (expiryEnd != std::string::npos) {
                    currentUserInfo.expiry = jsonResponse.substr(expiryStart, expiryEnd - expiryStart);
                }
            } else {
                // Number value (no quotes)
                size_t expiryEnd = jsonResponse.find_first_of(",}\n\r", valueStart);
                if (expiryEnd != std::string::npos) {
                    currentUserInfo.expiry = jsonResponse.substr(valueStart, expiryEnd - valueStart);
                }
            }
            
            LOGD("Extracted expiry: %s", currentUserInfo.expiry.c_str());
            
            // Check if account is expired
            if (!currentUserInfo.expiry.empty() && currentUserInfo.expiry != "9999") {
                try {
                    long long expiry = std::stoll(currentUserInfo.expiry);
                    long long currentTime = time(0);
                    LOGD("Expiry timestamp: %lld, Current time: %lld", expiry, currentTime);
                    
                    if (expiry < currentTime) {
                        LOGD("Account expired - blocking login");
                        return false;
                    }
                } catch (const std::exception& e) {
                    LOGD("Error parsing expiry timestamp: %s", e.what());
                    return false;
                }
            }
        }
    }
    
    // Extract Device type
    size_t devicePos = jsonResponse.find("\"Device\":", passwordSearchStart);
    if (devicePos != std::string::npos) {
        size_t deviceStart = jsonResponse.find("\"", devicePos + 9);
        size_t deviceEnd = jsonResponse.find("\"", deviceStart + 1);
        if (deviceStart != std::string::npos && deviceEnd != std::string::npos) {
            currentUserInfo.deviceType = jsonResponse.substr(deviceStart + 1, deviceEnd - deviceStart - 1);
        }
    }
    
    // Extract current HWID
    size_t hwidPos = jsonResponse.find("\"HWID\":", passwordSearchStart);
    if (hwidPos != std::string::npos) {
        size_t hwidStart = jsonResponse.find("\"", hwidPos + 7);
        size_t hwidEnd = jsonResponse.find("\"", hwidStart + 1);
        if (hwidStart != std::string::npos && hwidEnd != std::string::npos) {
            currentUserInfo.hwid = jsonResponse.substr(hwidStart + 1, hwidEnd - hwidStart - 1);
        }
    }
    
    // Extract HWID2 for double devices
    size_t hwid2Pos = jsonResponse.find("\"HWID2\":", passwordSearchStart);
    if (hwid2Pos != std::string::npos) {
        size_t hwid2Start = jsonResponse.find("\"", hwid2Pos + 8);
        size_t hwid2End = jsonResponse.find("\"", hwid2Start + 1);
        if (hwid2Start != std::string::npos && hwid2End != std::string::npos) {
            currentUserInfo.hwid2 = jsonResponse.substr(hwid2Start + 1, hwid2End - hwid2Start - 1);
        }
    }
    
    // Extract AccountType for role display
    size_t accountTypePos = jsonResponse.find("\"AccountType\":", passwordSearchStart);
    if (accountTypePos != std::string::npos) {
        size_t accountTypeStart = jsonResponse.find("\"", accountTypePos + 14);
        size_t accountTypeEnd = jsonResponse.find("\"", accountTypeStart + 1);
        if (accountTypeStart != std::string::npos && accountTypeEnd != std::string::npos) {
            currentUserInfo.accountType = jsonResponse.substr(accountTypeStart + 1, accountTypeEnd - accountTypeStart - 1);
        }
    }
    
    // Store username
    currentUserInfo.username = username;
    
    // Handle device binding based on device type
    std::string deviceHWID = generateHWID();
    LOGD("Device HWID: %s", deviceHWID.c_str());
    LOGD("Stored HWID: %s", currentUserInfo.hwid.c_str());
    
    if (currentUserInfo.deviceType == "single" || currentUserInfo.deviceType.empty()) {
        if (currentUserInfo.hwid.empty()) {
            // First time login - store HWID in HWID field
            if (updateHWIDInAirtable(currentUserInfo.recordId, deviceHWID, "single", "HWID")) {
                currentUserInfo.hwid = deviceHWID;
                LOGD("HWID stored successfully");
            } else {
                LOGD("Failed to store HWID");
                return false;
            }
        } else {
            // Check if HWID matches
            if (currentUserInfo.hwid != deviceHWID) {
                LOGD("HWID mismatch - key already used on another device");
                return false;
            }
        }
    } else if (currentUserInfo.deviceType == "double") {
        // Check if current device matches HWID or HWID2
        if (currentUserInfo.hwid == deviceHWID || currentUserInfo.hwid2 == deviceHWID) {
            LOGD("Device already bound - login successful");
        } else {
            // Try to bind to available slot
            if (currentUserInfo.hwid.empty()) {
                // Bind to HWID field
                if (updateHWIDInAirtable(currentUserInfo.recordId, deviceHWID, "double", "HWID")) {
                    currentUserInfo.hwid = deviceHWID;
                    LOGD("First device HWID stored successfully");
                } else {
                    LOGD("Failed to store first device HWID");
                    return false;
                }
            } else if (currentUserInfo.hwid2.empty()) {
                // Bind to HWID2 field
                if (updateHWIDInAirtable(currentUserInfo.recordId, deviceHWID, "double", "HWID2")) {
                    currentUserInfo.hwid2 = deviceHWID;
                    LOGD("Second device HWID stored successfully");
                } else {
                    LOGD("Failed to store second device HWID");
                    return false;
                }
            } else {
                // Both slots occupied
                LOGD("Maximum devices reached (2/2) - key already used");
                return false;
            }
        }
    } else if (currentUserInfo.deviceType == "unlimited") {
        // Unlimited devices - no HWID restriction
        LOGD("Unlimited device type - no HWID restriction");
    }
    
    LOGD("Authentication successful");
    return true;
}

// Validate user credentials against Airtable using JNI HTTP
bool validateUserCredentials(const std::string& username, const std::string& password) {
    // URL encode the username for the filter
    std::string encodedUsername = username;
    // Simple URL encoding for spaces and special characters
    size_t pos = 0;
    while ((pos = encodedUsername.find(" ", pos)) != std::string::npos) {
        encodedUsername.replace(pos, 1, "%20");
        pos += 3;
    }
    
    // Construct URL with filter
    std::string url = AIRTABLE_BASE_URL + "?filterByFormula={Username}='" + encodedUsername + "'";
    
    LOGD("Making request to: %s", url.c_str());
    
    // Make HTTP request
    std::string response = makeHttpRequest(url, AIRTABLE_TOKEN);
    
    if (response.empty()) {
        LOGD("HTTP request failed or returned empty response");
        return false;
    }
    
    LOGD("Airtable response: %s", response.c_str());
    
    // Parse response and validate credentials
    return parseAirtableResponse(response, username, password);
}

// Parse user:pass format from clipboard
std::pair<std::string, std::string> parseUserPass(const std::string& input) {
    size_t colonPos = input.find(':');
    if (colonPos == std::string::npos) {
        return std::make_pair("", "");
    }
    
    std::string username = input.substr(0, colonPos);
    std::string password = input.substr(colonPos + 1);
    
    // Trim whitespace
    username.erase(0, username.find_first_not_of(" \t\n\r"));
    username.erase(username.find_last_not_of(" \t\n\r") + 1);
    password.erase(0, password.find_first_not_of(" \t\n\r"));
    password.erase(password.find_last_not_of(" \t\n\r") + 1);
    
    return std::make_pair(username, password);
}

// JNI function to get text from the Android clipboard
std::string getClipboardText() {
    if (!jvm) return "";

    JNIEnv* env = nullptr;
    jvm->AttachCurrentThread(&env, nullptr);
    if (!env) return "";

    // Find the necessary Android classes
    jclass activityThreadClass = env->FindClass("android/app/ActivityThread");
    if (!activityThreadClass) {
        jvm->DetachCurrentThread();
        return "";
    }
    jmethodID currentApplicationMethod = env->GetStaticMethodID(activityThreadClass, "currentApplication", "()Landroid/app/Application;");
    if (!currentApplicationMethod) {
        jvm->DetachCurrentThread();
        return "";
    }
    jobject application = env->CallStaticObjectMethod(activityThreadClass, currentApplicationMethod);
    if (!application) {
        jvm->DetachCurrentThread();
        return "";
    }
    jclass contextClass = env->FindClass("android/content/Context");
    if (!contextClass) {
        jvm->DetachCurrentThread();
        return "";
    }
    jmethodID getSystemServiceMethod = env->GetMethodID(contextClass, "getSystemService", "(Ljava/lang/String;)Ljava/lang/Object;");
    if (!getSystemServiceMethod) {
        jvm->DetachCurrentThread();
        return "";
    }
    jfieldID clipboardServiceField = env->GetStaticFieldID(contextClass, "CLIPBOARD_SERVICE", "Ljava/lang/String;");
    if (!clipboardServiceField) {
        jvm->DetachCurrentThread();
        return "";
    }
    jobject clipboardService = env->GetStaticObjectField(contextClass, clipboardServiceField);

    // Get the ClipboardManager
    jobject clipboardManager = env->CallObjectMethod(application, getSystemServiceMethod, clipboardService);
    if (!clipboardManager) {
        jvm->DetachCurrentThread();
        return "";
    }
    jclass clipboardManagerClass = env->FindClass("android/content/ClipboardManager");
    if (!clipboardManagerClass) {
        jvm->DetachCurrentThread();
        return "";
    }
    jmethodID getPrimaryClipMethod = env->GetMethodID(clipboardManagerClass, "getPrimaryClip", "()Landroid/content/ClipData;");
    if (!getPrimaryClipMethod) {
        jvm->DetachCurrentThread();
        return "";
    }
    jobject clipData = env->CallObjectMethod(clipboardManager, getPrimaryClipMethod);
    if (!clipData) {
        jvm->DetachCurrentThread();
        return "";
    }
    jclass clipDataClass = env->FindClass("android/content/ClipData");
    if (!clipDataClass) {
        jvm->DetachCurrentThread();
        return "";
    }
    jmethodID getItemAtMethod = env->GetMethodID(clipDataClass, "getItemAt", "(I)Landroid/content/ClipData$Item;");
    if (!getItemAtMethod) {
        jvm->DetachCurrentThread();
        return "";
    }
    jobject clipItem = env->CallObjectMethod(clipData, getItemAtMethod, 0);
    if (!clipItem) {
        jvm->DetachCurrentThread();
        return "";
    }
    jclass clipItemClass = env->FindClass("android/content/ClipData$Item");
    if (!clipItemClass) {
        jvm->DetachCurrentThread();
        return "";
    }
    jmethodID coerceToTextMethod = env->GetMethodID(clipItemClass, "coerceToText", "(Landroid/content/Context;)Ljava/lang/CharSequence;");
    if (!coerceToTextMethod) {
        jvm->DetachCurrentThread();
        return "";
    }
    jobject charSequence = env->CallObjectMethod(clipItem, coerceToTextMethod, application);
    if (!charSequence) {
        jvm->DetachCurrentThread();
        return "";
    }

    // Convert the Java string to a C++ string
    jclass charSequenceClass = env->FindClass("java/lang/CharSequence");
    jmethodID toStringMethod = env->GetMethodID(charSequenceClass, "toString", "()Ljava/lang/String;");
    jstring javaString = (jstring)env->CallObjectMethod(charSequence, toStringMethod);
    const char* nativeString = env->GetStringUTFChars(javaString, 0);
    std::string result(nativeString);
    env->ReleaseStringUTFChars(javaString, nativeString);

    // Detach the thread and return
    jvm->DetachCurrentThread();
    return result;
}

inline EGLBoolean (*old_eglSwapBuffers)(EGLDisplay dpy, EGLSurface surface);
inline EGLBoolean hook_eglSwapBuffers(EGLDisplay dpy, EGLSurface surface) {
    eglQuerySurface(dpy, surface, EGL_WIDTH, &g_GlWidth);
    eglQuerySurface(dpy, surface, EGL_HEIGHT, &g_GlHeight);

    if (!g_IsSetup) {
        prevWidth = g_GlWidth;
        prevHeight = g_GlHeight;
        SetupImgui();
        g_IsSetup = true;
    }

    ImGuiIO &io = ImGui::GetIO();
    SetDarkGrayTheme();
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplAndroid_NewFrame(g_GlWidth, g_GlHeight);
    ImGui::NewFrame();

    // Touch input handling (your existing code)
    int touchCount = (((int (*)())(Class_Input__get_touchCount))());
    if (touchCount > 0) {
        UnityEngine_Touch_Fields touch = ((UnityEngine_Touch_Fields(*)(int))(Class_Input__GetTouch))(0);
        float reverseY = io.DisplaySize.y - touch.m_Position.fields.y;
        switch (touch.m_Phase) {
            case TouchPhase::Began:
            case TouchPhase::Stationary:
                io.MousePos = ImVec2(touch.m_Position.fields.x, reverseY);
                io.MouseDown[0] = true;
                break;
            case TouchPhase::Ended:
            case TouchPhase::Canceled:
                io.MouseDown[0] = false;
                clearMousePos = true;
                break;
            case TouchPhase::Moved:
                io.MousePos = ImVec2(touch.m_Position.fields.x, reverseY);
                break;
            default:
                break;
        }
    }
    
    DrawESP(g_GlWidth, g_GlHeight);

    // === NEW LOGIN LOGIC START ===
    if (isLoggedIn) {
        // --- Enhanced menu with user information ---
        // It will only run AFTER a successful login.
        ImGui::SetNextWindowSize(ImVec2((float) g_GlWidth * 0.65f, (float) g_GlHeight * 0.75f), ImGuiCond_Once);
        if (ImGui::Begin(OBFUSCATE("Black X Panel v2"), 0, ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse)) {
            
            // User Information Section
            ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1.0f), "User: %s", currentUserInfo.username.c_str());
            
            // Display creator info - show the creator's account type and name
            if (!currentUserInfo.createdBy.empty()) {
                // Show creator's AccountType and their username from CreatedBy field
                std::string creatorTypeDisplay = currentUserInfo.creatorAccountType;
                if (creatorTypeDisplay == "admin") {
                    creatorTypeDisplay = "Admin";
                } else if (creatorTypeDisplay == "seller") {
                    creatorTypeDisplay = "Seller";
                } else if (creatorTypeDisplay == "reseller") {
                    creatorTypeDisplay = "Reseller";
                }
                ImGui::TextColored(ImVec4(0.8f, 0.6f, 1.0f, 1.0f), "%s: %s", 
                    creatorTypeDisplay.c_str(), currentUserInfo.createdBy.c_str());
            }
            
            // Format and display expiry date with better error handling
            std::string expiryText = "Expiry: ";
            if (currentUserInfo.expiry.empty()) {
                expiryText += "Unknown";
                ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), expiryText.c_str());
            } else if (currentUserInfo.expiry == "9999") {
                expiryText += "Lifetime";
                ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), expiryText.c_str());
            } else {
                try {
                    time_t expiryTime = std::stoll(currentUserInfo.expiry);
                    time_t currentTime = time(0);
                    
                    // Check if already expired
                    if (expiryTime < currentTime) {
                        expiryText += "EXPIRED";
                        ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), expiryText.c_str());
                    } else {
                        struct tm* expiryTm = localtime(&expiryTime);
                        char expiryBuffer[100];
                        strftime(expiryBuffer, sizeof(expiryBuffer), "%Y-%m-%d %H:%M", expiryTm);
                        expiryText += expiryBuffer;
                        
                        // Check if expiring soon (within 24 hours)
                        if (expiryTime - currentTime < 86400) { // 24 hours
                            ImGui::TextColored(ImVec4(1.0f, 0.5f, 0.0f, 1.0f), expiryText.c_str());
                        } else {
                            ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), expiryText.c_str());
                        }
                    }
                } catch (const std::exception& e) {
                    expiryText += "Invalid";
                    ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), expiryText.c_str());
                    LOGD("Error displaying expiry: %s", e.what());
                }
            }
            
            // Device type info
            if (currentUserInfo.deviceType == "unlimited") {
                ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "Device: Unlimited");
            } else if (currentUserInfo.deviceType == "double") {
                ImGui::TextColored(ImVec4(0.0f, 1.0f, 1.0f, 1.0f), "Device: Double");
            } else {
                ImGui::TextColored(ImVec4(1.0f, 1.0f, 0.0f, 1.0f), "Device: Single");
            }
            
            ImGui::Separator();
            ImGui::Spacing();
            
            // Features Section
            ImGui::TextColored(ImVec4(1.0f, 0.8f, 0.0f, 1.0f), "Features:");
            ImGui::Spacing();
            
            Toggle(OBFUSCATE("Enable Features"), &Enable);
            ImGui::Spacing();
            
            ImGui::TextColored(ImVec4(0.8f, 0.8f, 0.8f, 1.0f), "ESP Options:");
            Toggle(OBFUSCATE("Esp Line"), &Config.ESP.Line);
            Toggle(OBFUSCATE("Esp Box"), &Config.ESP.Box);
            
            ImGui::Spacing();
            ImGui::TextColored(ImVec4(0.8f, 0.8f, 0.8f, 1.0f), "Aimbot Options:");
            Toggle("AimBot", &Aimbot);
            ImGui::SliderFloat(OBFUSCATE("Headshot Percentage"), &headshotPercentage, 0.0f, 100.0f, "%.1f%%");
            ImGui::Combo("Trigger", &AimWhen, dir, IM_ARRAYSIZE(dir));
            ImGui::SliderFloat(OBFUSCATE("FOV"), &Size, 0.0f, 180.0f, "%.f");
            Toggle(OBFUSCATE("Hide FOV"), &HideFOV);
        }
        ImGui::End();
    } else {
        // --- This is the NEW Login Window ---
        // It will show if the user is NOT logged in.
        static std::string loginError = "";
        
        // Center the login window
        ImGui::SetNextWindowPos(ImVec2(g_GlWidth / 2.0f, g_GlHeight / 2.0f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
        ImGui::SetNextWindowSize(ImVec2(450, 250), ImGuiCond_Always);
        
        ImGui::Begin("Login Required", NULL, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
        
        ImGui::Text("Please paste your credentials to login.");
        ImGui::Text("Format: username:password");
        ImGui::Spacing();
        
        if (ImGui::Button("Paste and Login", ImVec2(-1, 80))) {
            std::string clipboard = getClipboardText();
            
            // Parse user:pass format from clipboard
            auto userPass = parseUserPass(clipboard);
            std::string username = userPass.first;
            std::string password = userPass.second;
            
            if (username.empty() || password.empty()) {
                loginError = "Invalid format! Use: username:password";
            } else {
                LOGD("Attempting login for user: %s", username.c_str());
                // Validate credentials against Airtable server using JNI HTTP
                if (validateUserCredentials(username, password)) {
                    isLoggedIn = true;
                    loginError = "";
                    LOGD("Login successful for user: %s", username.c_str());
                } else {
                    // Check if it's a device binding issue
                    if (!currentUserInfo.hwid.empty()) {
                        std::string deviceHWID = generateHWID();
                        bool hwidMatch = false;
                        
                        if (currentUserInfo.deviceType == "single") {
                            hwidMatch = (currentUserInfo.hwid == deviceHWID);
                        } else if (currentUserInfo.deviceType == "double") {
                            // Check if current device HWID is in the comma-separated list
                            hwidMatch = (currentUserInfo.hwid.find(deviceHWID) != std::string::npos);
                        } else if (currentUserInfo.deviceType == "unlimited") {
                            hwidMatch = true; // Unlimited devices always pass HWID check
                        }
                        
                        if (!hwidMatch) {
                            if (currentUserInfo.deviceType == "double") {
                                // Count existing HWIDs
                                int hwidCount = 1;
                                for (char c : currentUserInfo.hwid) {
                                    if (c == ',') hwidCount++;
                                }
                                if (hwidCount >= 2) {
                                    loginError = "Key already used on maximum devices (2/2)!";
                                } else {
                                    loginError = "Key already used on another device!";
                                }
                            } else {
                                loginError = "Key already used on another device!";
                            }
                        } else {
                            loginError = "Invalid credentials or expired account!";
                        }
                    } else {
                        loginError = "Invalid credentials or expired account!";
                    }
                    LOGD("Login failed for user: %s", username.c_str());
                }
            }
        }
        
        // Display the error message if there is one
        if (!loginError.empty()) {
            ImGui::Spacing();
            ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), loginError.c_str());
        }
        
        ImGui::End();
    }
    // === NEW LOGIN LOGIC END ===
    
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    return old_eglSwapBuffers(dpy, surface);
}

typedef unsigned long DWORD;
static uintptr_t libBase;

inline void StartGUI() {
    void *ptr_eglSwapBuffer = DobbySymbolResolver("/system/lib/libEGL.so", "eglSwapBuffers");
    if (ptr_eglSwapBuffer != nullptr) {
        DobbyHook((void *)ptr_eglSwapBuffer, (void *)hook_eglSwapBuffers, (void **)&old_eglSwapBuffers);
        LOGD("GUI started successfully");
    }
}

void hack_thread() {
    // Sleep for a few seconds to give the app time to load
    sleep(5);
    
    pid_t pid = getpid();
    LOGD("Hack Thread initiated for PID: %i", pid);

    // Wait until libil2cpp.so is loaded
    do {
        il2cpp_base = get_module_base(pid, "libil2cpp.so");
        sleep(1);
    } while (il2cpp_base == 0);

    LOGD("libil2cpp.so found at address: 0x%" PRIxPTR, il2cpp_base);

    // Now that the library is loaded, we can proceed
    Il2CppAttach();
    
    // If you have Your own bypass then past here 🙂
    // =======
    
    //=======
    
    StartGUI();
}