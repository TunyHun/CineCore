#include "InputUtils.h"
#include "FileUtils.h"

#include <iostream>
#include <cmath>

using namespace std;

CMyString InputString(const CMyString& prompt)
{
	while (true) {
		cout << prompt << flush;

		CMyString line;

		if (!ReadLine(cin, line)) {
			throw InputEnded();
		}

		line = line.Trim();

		if (line.Length() == 0) {
			cout << "Input Cannot Be Empty.\n";
			continue;
		}

		return line;
	}
}

int InputInt(const CMyString& prompt)
{
	while (true) {
		CMyString line = InputString(prompt);

		try {
			return line.ToInt();
		}
		catch (const invalid_argument&) {
			cout << "Invalid Integer. Please Try Again.\n";
		}
		catch (const out_of_range&) {
			cout << "Integer Out Of Range. Please Try Again.\n";
		}
		catch (const overflow_error&) {
			cout << "Integer Overflow. Please Try Again.\n";
		}
	}
}

int InputInt(const CMyString& prompt, int minValue, int maxValue)
{
	if (minValue > maxValue) {
		throw invalid_argument("Invalid Input Range");
	}

	while (true) {
		int value = InputInt(prompt);

		if (value >= minValue && value <= maxValue) return value;

		cout << "Value Must Be Between "
			 << minValue << " And " << maxValue << ".\n";
	}
}

double InputDouble(const CMyString& prompt)
{
	while (true) {
		CMyString line = InputString(prompt);

		try {
			double value = line.ToDouble();

			if (!isfinite(value)) {
				cout << "Invalid Real Number.\n";
				continue;
			}

			return value;
		}
		catch (const invalid_argument&) {
			cout << "Invalid Real Number. Please Try Again.\n";
		}
		catch (const out_of_range&) {
			cout << "Number Out Of Range. Please Try Again.\n";
		}
		catch (const overflow_error&) {
			cout << "Number Overflow. Please Try Again.\n";
		}
	}
}

bool InputYesNo(const CMyString& prompt)
{
	while (true) {
		CMyString line = InputString(prompt);

		line = line.ToUpper();

		if (line == "Y" || line == "YES") return true;
		if (line == "N" || line == "NO") return false;

		cout << "Please Enter Y Or N.\n";
	}
}

void Pause()
{
	cout << "\nPress Enter To Continue..." << flush;

	CMyString line;

	if (!ReadLine(cin, line)) {
		throw InputEnded();
	}
}
