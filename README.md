# 🌱 SmartCrop – Intelligent Crop Suitability & Planting Guidance System

**SmartCrop** is a C++ agricultural decision-support application designed to help farmers make more informed planting decisions using historical weather data, soil conditions, irrigation requirements, and crop-specific agricultural requirements.

The system evaluates whether a selected crop is suitable for a particular farming location and season. It analyzes historical environmental conditions, calculates a suitability score, and generates practical recommendations to guide farmers before planting.

---

## 📌 Table of Contents

- [Overview](#-overview)
- [Key Features](#-key-features)
- [Supported Locations](#-supported-locations)
- [Supported Crops](#-supported-crops)
- [How It Works](#-how-it-works)
- [Scoring System](#-scoring-system)
- [Project Structure](#-project-structure)
- [Technologies Used](#-technologies-used)
- [Installation and Setup](#-installation-and-setup)
- [Running the Application](#-running-the-application)
- [Sample Workflow](#-sample-workflow)
- [Generated Reports](#-generated-reports)
- [Data Sources](#-data-sources)
- [Limitations](#-limitations)
- [Future Improvements](#-future-improvements)
- [Author](#-author)

---

## 🌍 Overview

Agricultural productivity depends on several environmental factors, including temperature, rainfall, soil conditions, and water availability.

Choosing an unsuitable crop or planting season can expose farmers to unnecessary agricultural risks.

SmartCrop addresses this challenge by providing a structured approach to evaluating crop suitability.

Farmers enter basic information about their farms, select a location, planting season, and crop, and provide their soil pH and planned irrigation.

The application then:

1. Retrieves historical weather records for the selected location.
2. Analyzes weather conditions across four corresponding historical seasons.
3. Compares the environmental conditions with the selected crop's requirements.
4. Evaluates water availability, temperature, rainfall, humidity, and soil pH.
5. Calculates an overall crop suitability score.
6. Provides a planting recommendation and actionable advice.
7. Generates a PDF report containing the analysis.

The objective is to make agricultural information more accessible and support better-informed planting decisions.

## ✨ Key Features

### 1. Location-Based Agricultural Analysis

Farmers can select from eight supported South African locations. Each location has its own historical weather dataset.

### 2. Seasonal Crop Selection

The application supports four agricultural seasons:

- Summer
- Autumn
- Winter
- Spring

Available crops are automatically adjusted according to the selected season.

### 3. Historical Weather Analysis

SmartCrop processes historical weather information to calculate:

- Average temperature.
- Total seasonal rainfall.
- Average relative humidity.

The system uses four historical seasons corresponding to the farmer's selected planting season.

### 4. Soil pH Assessment

Farmers enter their soil pH values. SmartCrop compares these values against the selected crop's minimum, preferred, and maximum pH requirements.

### 5. Water Availability Assessment

The application considers historical rainfall and planned irrigation to assess whether available water meets the crop's minimum water requirement.

### 6. Crop Suitability Scoring

SmartCrop evaluates five agricultural indicators and calculates an overall score out of 11.

### 7. Planting Recommendations

Based on the calculated score, the application provides a planting decision and practical recommendations concerning environmental conditions that may require attention.

### 8. PDF Report Generation

Farmers can generate a downloadable PDF report containing their crop assessment, environmental analysis, suitability score, and recommended next steps.

### 9. Input Validation

The application includes input validation to prevent invalid entries, including non-numeric values, negative measurements, and soil pH values outside the accepted 0–14 range.

---

## 📍 Supported Locations

SmartCrop currently supports eight locations in South Africa:

| No. | Location     |
| --- | ------------ |
| 1   | Bethlehem    |
| 2   | Welkom       |
| 3   | Bloemfontein |
| 4   | Kroonstad    |
| 5   | Bothaville   |
| 6   | Ficksburg    |
| 7   | Harrismith   |
| 8   | Sasolburg    |

Each location has a corresponding CSV weather dataset used during the analysis.

## 🌾 Supported Crops

SmartCrop currently supports nine crops.

| Crop       | Supported Seasons |
| ---------- | ----------------- |
| Maize      | Spring, Summer    |
| Soybeans   | Spring            |
| Sunflowers | Spring, Summer    |
| Sorghum    | Spring, Summer    |
| Dry Beans  | Spring, Summer    |
| Groundnuts | Summer            |
| Wheat      | Autumn, Winter    |
| Oats       | Autumn, Winter    |
| Barley     | Winter            |

Crop requirements are maintained in `crop_requirements.csv`, allowing agricultural parameters to be updated independently of the main C++ program.

---

## ⚙️ How It Works

SmartCrop follows a structured agricultural assessment process.

**Step 1: Farmer Information**

The farmer enters their name and selects their farming location.

**Step 2: Season and Crop Selection**

The farmer selects a planting season. The system displays crops supported for that season.

**Step 3: Soil and Irrigation Information**

The farmer provides:

- Soil pH (0–14).
- Planned irrigation (millimeters).

**Step 4: Historical Weather Retrieval**

SmartCrop retrieves the corresponding historical weather records from the selected location's CSV file.

It calculates seasonal averages for temperature and humidity, alongside total rainfall.

**Step 5: Agricultural Suitability Assessment**

The application compares the available environmental information against the selected crop's agricultural requirements.

**Step 6: Scoring and Recommendation**

The system calculates a suitability score and evaluates whether planting is recommended.

**Step 7: Report Generation**

A detailed PDF report is generated for the farmer to retain and review.

---

## 📊 Scoring System

SmartCrop uses a weighted scoring approach with a maximum possible score of 11 points.

| Assessment Indicator    | Maximum Points |
| ----------------------- | -------------: |
| Water availability      |              4 |
| Temperature suitability |              3 |
| Rainfall pattern        |              2 |
| Humidity pattern        |              1 |
| Soil pH suitability     |              1 |
| **Total**               |         **11** |

### Water Availability (0–4 points)

The system awards partial points depending on how the combined historical rainfall and planned irrigation compare with the crop's minimum water requirement.

### Temperature (0–3 points)

Three points are awarded when the average historical temperature falls within the crop's preferred temperature range.

### Rainfall (0–2 points)

Two points are awarded when the most recent historical season's rainfall is within ±2 mm of the four-season average.

### Humidity (0–1 point)

One point is awarded when the most recent seasonal humidity is within ±3 percentage points of the four-season average.

### Soil pH (0–1 point)

The soil pH assessment contributes one point when the entered value falls within the crop's preferred pH range.

The resulting score is used by the application's planting decision logic to generate a recommendation.

**Important:** This scoring system is a simplified agricultural screening tool. It should not be interpreted as a guaranteed prediction of crop yield or planting success.

---

## 📁 Project Structure

```text
SmartCrop/
│
├── smartcrop.cpp
│
├── crop_requirements.csv
│
├── Bethlehem.csv
├── Bloemfontein.csv
├── Bothaville.csv
├── Ficksburg.csv
├── Harrismith.csv
├── Kroonstad.csv
├── Sasolburg.csv
├── Welkom.csv
│
└── README.md
```

### Main Files

| File                    | Description                                                                    |
| ----------------------- | ------------------------------------------------------------------------------ |
| `smartcrop.cpp`         | Main C++ application containing the agricultural assessment logic.             |
| `crop_requirements.csv` | Crop-specific temperature, soil pH, water requirements, and source references. |
| `Bethlehem.csv`         | Historical weather records for Bethlehem.                                      |
| `Bloemfontein.csv`      | Historical weather records for Bloemfontein.                                   |
| `Bothaville.csv`        | Historical weather records for Bothaville.                                     |
| `Ficksburg.csv`         | Historical weather records for Ficksburg.                                      |
| `Harrismith.csv`        | Historical weather records for Harrismith.                                     |
| `Kroonstad.csv`         | Historical weather records for Kroonstad.                                      |
| `Sasolburg.csv`         | Historical weather records for Sasolburg.                                      |
| `Welkom.csv`            | Historical weather records for Welkom.                                         |

**Note:** Keep all required CSV files in the same working directory as the compiled application. The application accesses these files using relative paths.

---

## 💻 Technologies Used

- **C++** – Core programming language.
- **CSV** – Storage and retrieval of agricultural and historical weather datasets.
- **File Handling** – Reading agricultural data and generating reports.
- **Dynamic Memory Allocation** – Managing historical seasonal data during execution.
- **Standard C++ Libraries** – Input validation, mathematical calculations, string processing, and report generation.
- **PDF Generation** – Built-in PDF creation functionality using standard C++ file operations.

The project does not require an external machine-learning framework or a third-party PDF library.

---

## 🚀 Installation and Setup

### Prerequisites

You need:

- A computer running Windows, macOS, or Linux.
- A C++ compiler supporting C++17 or later.
- Git (optional, for cloning the repository).

### 1. Clone the Repository

```bash
git clone https://github.com/Melvin-Manzi/SmartCrop.git
```

### 2. Navigate to the Project Directory

```bash
cd SmartCrop
```

### 3. Compile the Application

Using GCC or G++:

```bash
g++ -std=c++17 -Wall -Wextra smartcrop.cpp -o smartcrop
```

On Windows using MinGW:

```bash
g++ -std=c++17 -Wall -Wextra smartcrop.cpp -o smartcrop.exe
```

---

## ▶️ Running the Application

### macOS / Linux

```bash
./smartcrop
```

### Windows

```bash
smartcrop.exe
```

Once the application starts, follow the instructions displayed in the terminal.

**Important:** Run the executable from the project directory so that the application can locate its CSV datasets.

---

## 🧪 Sample Workflow

A typical interaction follows this sequence:

```text
====================================================
                      SMARTCROP
          Crop guidance for your farm
            INPUT CHECKS ACTIVE
====================================================

Farmer's name: John

Choose location:
1. Bethlehem
2. Welkom
3. Bloemfontein
4. Kroonstad
5. Bothaville
6. Ficksburg
7. Harrismith
8. Sasolburg

Your choice: 1

Choose season:
1. Summer
2. Autumn
3. Winter
4. Spring

Your choice: 1

Choose crop:
1. sunflowers
2. groundnuts
3. sorghum
4. dry beans
5. maize

Your choice: 5

Enter your soil pH (0 to 14): 6.5

Enter planned irrigation for this season (mm): 200
```

*Illustrative inputs only. Actual results depend on the selected datasets and crop requirements.*

The application proceeds to analyze the historical weather records and display the resulting agricultural assessment.

---

## 📄 Generated Reports

SmartCrop generates a PDF report containing:

- Farmer identification.
- Selected farming location.
- Selected season and crop.
- Overall planting decision.
- Crop suitability score.
- Temperature assessment.
- Soil pH assessment.
- Water availability assessment.
- Historical rainfall analysis.
- Humidity analysis.
- Recommended next steps.

Reports are saved in the application's working directory.

The PDF uses a structured layout with blue headings, black body text, and automatic page continuation for longer reports.

If PDF generation fails, the application retains a text report as a backup.

---

## 📚 Data Sources

The project incorporates crop requirement references and historical weather datasets.

### Crop Requirements

Agricultural crop requirement references are recorded directly in `crop_requirements.csv`.

Sources include:

- [FAO Ecocrop Database](https://ecocrop.apps.fao.org/ecocrop/srv/en/home)
- [Food and Agriculture Organization (FAO)](https://www.fao.org/)

### Historical Weather Data

The location-specific CSV files contain historical daily weather information, including:

- Year.
- Day of the year.
- Average temperature.
- Maximum temperature.
- Minimum temperature.
- Relative humidity.
- Rainfall.

The datasets are structured to support historical seasonal comparisons.
