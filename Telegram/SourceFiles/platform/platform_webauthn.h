/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/

#pragma once

class QWidget;

namespace Data::Passkey {
struct RegisterData;
struct LoginData;
} // namespace Data::Passkey

namespace Platform::WebAuthn {

enum class Error {
	None,
	Cancelled,
	UnsignedBuild,
	Native,
	Other,
};

struct LoginResult {
	QByteArray clientDataJSON;
	QByteArray credentialId;
	QByteArray authenticatorData;
	QByteArray signature;
	QByteArray userHandle;
	Error error = Error::None;
};

struct RegisterResult {
	QByteArray credentialId;
	QByteArray attestationObject;
	QByteArray clientDataJSON;
	bool success = false;
	Error error = Error::None;
};

[[nodiscard]] bool IsSupported();
void RegisterKey(
	not_null<QWidget*> parent,
	const Data::Passkey::RegisterData &data,
	Fn<void(RegisterResult result)> callback);
void Login(
	not_null<QWidget*> parent,
	const Data::Passkey::LoginData &data,
	Fn<void(LoginResult result)> callback);

// A passkey kept by the app itself, never leaving this computer.
[[nodiscard]] bool LocalOnlySupported();
[[nodiscard]] bool HasLocalOnlyKeys(bool testServer);
void RegisterKeyLocalOnly(
	const Data::Passkey::RegisterData &data,
	bool testServer,
	Fn<void(RegisterResult result)> callback);
void LoginLocalOnly(
	const Data::Passkey::LoginData &data,
	bool testServer,
	Fn<void(LoginResult result)> callback);
void RemoveKeyLocalOnly(const QString &credentialId);

} // namespace Platform::WebAuthn
