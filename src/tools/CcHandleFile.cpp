//------------------------------------------------------------------------
// GitHub Repo
// (c) by GrSoft
//------------------------------------------------------------------------
/// Revision: 0.1
/// Date:     2025/03/02
/// Author:   GRIMM Rolf
/// Funktion: File - Handler
//------------------------------------------------------------------------
#include "CcHandleFile.h"

using namespace std;

/// @brief
/// @param filename
FileHandler::FileHandler(const std::string& strFilePath) : file_path_(strFilePath) {}

/// @brief
FileHandler::~FileHandler() {
  // geht nicht, da CfgFile im <readkeydata> definiert ist
  //  und hoffentlich beim Beenden der Methode gschlossen wird
  //if (CfgFile.is_open())
  //  CfgFile.close();
}

/// @brief Leerzeichen entfernen
/// @param str
/// @return
string FileHandler::trim(const string& str) {
  size_t first = str.find_first_not_of(' ');
  if (std::string::npos == first) {
      return str;
  }
  size_t last = str.find_last_not_of(' ');
  return str.substr(first, (last - first + 1));
}

/// @brief  ConfigDatei auslesen
/// @param  strKey
/// @return result / -1 error
int16_t FileHandler::readkeydata(const string& strKey) {
  string line;
  uint16_t iValue = 0;

  ifstream CfgFile(file_path_);
  if (!CfgFile) {
    cerr << "Fehler beim Öffnen der Datei: " << file_path_ << endl;
    return -1;
  }
  else {    // Schlüssel, den wir auslesen möchten
    // Jede Zeile der Datei durchgehen und nach dem Schlüssel suchen
    while (getline(CfgFile, line)) {
      size_t pos = line.find('=');
      if (pos != string::npos) {
        string current_key = trim(line.substr(0, pos));
        if (current_key == strKey) {
          iValue = stoi(line.substr(pos + 1));
          break;
        }
      }
    }
  }
  CfgFile.close();
  return iValue;
}

// END
