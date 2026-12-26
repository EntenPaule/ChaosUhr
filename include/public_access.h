#pragma once

#ifdef CHAOSUHR_PUBLIC_BUILD
#include "device_platform.h"
#include "chaos_errors.h"
#include "public_credentials.h"
#include "request_security.h"
#include "admin_sessions.h"
#include <functional>

class PublicAccess {
 public:
  explicit PublicAccess(ClockWebServer& server):server_(server){}
  void begin();
  void startInitialPortal();
#ifdef ARDUINO
  bool setSerialSetupCode(const char* code);
  bool printSerialSetupInfo();
  bool setupApMatches(const char* code) const;
#endif
  void serveSetup();
  void loop();
  bool ready() const {return credentialsReady(credentials_);}
  bool provisioning() const {return !locked_ && !ready() && !resetPending(credentials_) && action_==Action::None;}
  bool pending() const {return action_!=Action::None;}
  bool resetting() const {return action_==Action::Reset;}
  bool validMutationToken();
  bool authenticate();
  bool requestOriginAllowed();
  bool bodyAllowed();
  bool migrate();
  void restartAfterUpdate();
  bool migrationPending()const{return ready() && credentials_.version==1;}
  bool locked()const{return locked_;}
  void setResetStorage(std::function<bool()> callback){resetStorage_=callback;}
  const char* setupPassword() const {return ready()?credentials_.setupPassword:initialCode_;}
  const char* setupSsid() const {return ssid_;}
  const char* portalToken()const{return token_;}
 private:
  enum class Action {None,Restart,Reset};
  ClockWebServer& server_;
  DeviceCredentials credentials_={};
  char initialCode_[13]={},ssid_[32]={},token_[33]={},loginToken_[33]={};
  AdminSessions sessions_;
#if defined(ESP32) || defined(ESP8266)
  struct RestartSession {
    uint64_t startedUs=0;
    uint8_t fingerprint[32]={};
    uint8_t credentialSalt[16]={};
  } restartSession_;
#ifdef ESP8266
  uint32_t restartStartMs_=0;
#endif
  void saveRestartSession();
  void loadRestartSession();
  bool resumeRestartSession();
#endif
  uint32_t failWindow_=0;
  uint8_t failedLogins_=0;bool locked_=false;
  Action action_=Action::None;
  uint32_t actionStarted_=0,actionDelay_=250;
  std::function<bool()> resetStorage_;
  bool viaSetupAP();
  ErrorCode policyError_=ErrorCode::AUTH_ORIGIN;
  bool tokenMatches();
  bool loginAllowed();
  int sessionSlot(bool report,bool probe=false);
  void clearCookie();
  void issueSession(int slot,uint32_t idleMs=0,bool resumed=false);
  void loginApi();
  void loginChallengeApi();
  void logoutApi();
  void activityApi();
  void sessionApi();
  void provisionApi();
  void resetApi();
  void error(int status,ErrorCode code);
};
#endif
