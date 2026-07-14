const express = require("express");
const cors = require("cors");
const axios = require("axios");
const bodyParser = require("body-parser");

const app = express();
const PORT = 5000;
const ESP32_IP = "http://192.168.231.34"; // Replace with your ESP32's actual IP

app.use(cors());
app.use(express.json());
app.use(express.static("public"));
app.use(bodyParser.json());

// Fetch real-time bin data from ESP32
app.get("/bins", async (req, res) => {
    try {
        // Fetch bin data from ESP32 web server
        const response = await axios.get(`${ESP32_IP}/get-bin-data`);
        const binData = response.data;

        // Ensure response contains bin data
        if (!binData || !("bin1" in binData) || !("bin2" in binData)) {
            throw new Error("Invalid data received from ESP32");
        }

        res.json([
            { id: "Bin 1", level: binData.bin1 },
            { id: "Bin 2", level: binData.bin2 }
        ]);
    } catch (error) {
        console.error("❌ Error fetching bin data:", error.message);
        res.status(500).json({ error: "Failed to fetch bin data from ESP32" });
    }
});

// Handle waste report submission
app.post("/report-waste", (req, res) => {
    try {
        const { binNumber, problemDescription } = req.body;
        console.log(`📌 Waste report submitted: Bin ${binNumber}, Issue: ${problemDescription}`);
        res.json({ message: "✅ Waste report received successfully!" });
    } catch (error) {
        console.error("❌ Error handling waste report:", error.message);
        res.status(500).json({ error: "Failed to submit waste report" });
    }
});

// Handle waste classification (Simulated ML Model)
app.post("/classify-waste", (req, res) => {
    try {
        const { wasteType } = req.body;
        const classification = wasteType.toLowerCase().includes("food") ? "Organic Waste" : "Recyclable Waste";
        res.json({ classification });
    } catch (error) {
        console.error("❌ Error classifying waste:", error.message);
        res.status(500).json({ error: "Failed to classify waste" });
    }
});

// Start Server
app.listen(PORT, () => console.log(`✅ Server running at http://localhost:${PORT}`));
