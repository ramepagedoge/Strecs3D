#include "SettingsManager.h"
#include <QStandardPaths>
#include <QDir>
#include <QFile>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

SettingsManager::SettingsManager() {
    // コンストラクタで設定を読み込み
    if (!load()) {
        // ファイルが存在しない場合はデフォルト値で保存
        save();
    }
}

SettingsManager& SettingsManager::instance() {
    static SettingsManager instance;
    return instance;
}

QString SettingsManager::getSettingsFilePath() {
    QString appDataLocation = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    return appDataLocation + "/settings.json";
}

bool SettingsManager::ensureConfigDirectory() {
    QString appDataLocation = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir dir(appDataLocation);
    if (!dir.exists()) {
        return dir.mkpath(".");
    }
    return true;
}

void SettingsManager::setMinDensity(int value) {
    m_minDensity = value;
}

void SettingsManager::setMaxDensity(int value) {
    m_maxDensity = value;
}

void SettingsManager::setSafetyFactor(double value) {
    m_safetyFactor = value;
}

void SettingsManager::setZStressFactor(double value) {
    m_zStressFactor = value;
}

void SettingsManager::setRegionCount(int value) {
    m_regionCount = value;
}

bool SettingsManager::save() {
    if (!ensureConfigDirectory()) {
        return false;
    }

    json j;
    j["infill"]["min_density"] = m_minDensity;
    j["infill"]["max_density"] = m_maxDensity;
    j["infill"]["pattern"] = m_infillPattern;
    j["slicer"]["type"] = m_slicerType;
    j["material"]["type"] = m_materialType;
    j["safety"]["factor"] = m_safetyFactor;
    j["safety"]["z_stress_factor"] = m_zStressFactor;
    j["infill"]["region_count"] = m_regionCount;
    j["ui"]["language"] = m_language;

    QString filePath = getSettingsFilePath();
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        return false;
    }

    std::string dumped = j.dump(2);
    qint64 written = file.write(dumped.data(), static_cast<qint64>(dumped.size()));
    file.close();
    return written == static_cast<qint64>(dumped.size());
}

bool SettingsManager::load() {
    QString filePath = getSettingsFilePath();
    QFile qfile(filePath);
    if (!qfile.exists() || !qfile.open(QIODevice::ReadOnly)) {
        return false;
    }

    QByteArray rawData = qfile.readAll();
    qfile.close();

    try {
        json j = json::parse(rawData.constData(), rawData.constData() + rawData.size());

        if (j.contains("infill")) {
            auto& inf = j["infill"];
            if (inf.contains("min_density")) {
                m_minDensity = inf["min_density"].get<int>();
            }
            if (inf.contains("max_density")) {
                m_maxDensity = inf["max_density"].get<int>();
            }
            if (inf.contains("pattern")) {
                m_infillPattern = inf["pattern"].get<std::string>();
            }
            if (inf.contains("region_count")) {
                m_regionCount = inf["region_count"].get<int>();
            }
        } else if (j.contains("density_slider")) {
            // Backward compatibility: read old key
            auto& ds = j["density_slider"];
            if (ds.contains("min_density")) {
                m_minDensity = ds["min_density"].get<int>();
            }
            if (ds.contains("max_density")) {
                m_maxDensity = ds["max_density"].get<int>();
            }
        }
        
        if (j.contains("slicer")) {
            auto& sl = j["slicer"];
            if (sl.contains("type")) {
                m_slicerType = sl["type"].get<std::string>();
            }
        }

        if (j.contains("material")) {
            auto& mat = j["material"];
            if (mat.contains("type")) {
                m_materialType = mat["type"].get<std::string>();
            }
        }

        if (j.contains("safety")) {
            auto& sf = j["safety"];
            if (sf.contains("factor")) {
                m_safetyFactor = sf["factor"].get<double>();
            }
            if (sf.contains("z_stress_factor")) {
                m_zStressFactor = sf["z_stress_factor"].get<double>();
            }
        }

        if (j.contains("ui")) {
            auto& ui = j["ui"];
            if (ui.contains("language")) {
                m_language = ui["language"].get<std::string>();
            }
        }
        return true;
    } catch (const json::exception&) {
        return false;
    }
}
