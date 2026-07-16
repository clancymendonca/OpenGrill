#pragma once
#include <Arduino.h>

/**
 * @brief Manages secure JWT authentication and token refresh loops with the FastAPI backend.
 * Provides the unique device ID (MAC-based) and JWT access tokens for secure endpoints.
 */
class AuthenticationManager {
public:
    /**
     * @brief Construct a new AuthenticationManager object.
     */
    AuthenticationManager();

    /**
     * @brief Initializes authentication state, loads stored refresh tokens, and retrieves unique MAC ID.
     */
    void begin();

    /**
     * @brief Monitors token lifespan and handles background refresh calls.
     */
    void update();

    /**
     * @brief Attempts login to the backend using device credentials.
     * Falls back to a mock token if the backend is unreachable (simulation resilience).
     * @return true if successfully authenticated.
     */
    bool authenticate();

    /**
     * @brief Invokes the token renewal API.
     * @return true if refresh succeeded.
     */
    bool refreshToken();

    /**
     * @brief Checks if a valid JWT is active.
     * @return true if authenticated.
     */
    bool isAuthenticated() const;

    /**
     * @brief Retrieves the active JWT access token.
     * @return String JWT token.
     */
    String getAccessToken() const;

    /**
     * @brief Gets the MAC-based Unique Device ID.
     * @return String device ID.
     */
    String getDeviceId() const;

private:
    String m_deviceId;                  ///< Unique MAC address string
    String m_accessToken;               ///< Memory cached JWT access token
    String m_refreshToken;              ///< Persisted refresh token
    uint32_t m_tokenExpiryTime;         ///< Millis timestamp when access token expires
    uint32_t m_lastRefreshAttempt;      ///< Throttling timestamp for refreshes
    bool m_authenticated;               ///< True if successfully logged in

    /**
     * @brief Populates the unique device ID based on efuse MAC.
     */
    void generateDeviceId();

    /**
     * @brief Dispatches the login HTTPS POST request.
     */
    bool executeLoginRequest();

    /**
     * @brief Dispatches the token refresh HTTPS POST request.
     */
    bool executeRefreshRequest();
};

extern AuthenticationManager authenticationManager;
