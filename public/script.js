document.addEventListener("DOMContentLoaded", function () {
    async function fetchBinData() {
        try {
            const response = await fetch("/bins");
            const bins = await response.json();

            bins.forEach(bin => {
                const fillElement = document.getElementById(`${bin.id.toLowerCase().replace(" ", "")}-fill`);
                const statusElement = document.getElementById(`${bin.id.toLowerCase().replace(" ", "")}-status`);
                fillElement.style.width = `${bin.level}%`;
                fillElement.style.backgroundColor = bin.level > 80 ? "red" : bin.level > 50 ? "orange" : "green";
                statusElement.textContent = `Fill Level: ${bin.level}%`;
            });
        } catch (error) {
            console.error("Error fetching bin data:", error);
        }
    }

    fetchBinData();
    setInterval(fetchBinData, 5000);

    document.getElementById("reportWasteBtn").addEventListener("click", () => {
        document.getElementById("reportModal").style.display = "block";
    });

    document.querySelector(".close").addEventListener("click", () => {
        document.getElementById("reportModal").style.display = "none";
    });

    document.getElementById("submitReport").addEventListener("click", async () => {
        const binNumber = document.getElementById("binNumber").value;
        const problemDescription = document.getElementById("problemDescription").value;

        await fetch("/report-waste", {
            method: "POST",
            headers: { "Content-Type": "application/json" },
            body: JSON.stringify({ binNumber, problemDescription })
        });

        alert("Waste report submitted!");
        document.getElementById("reportModal").style.display = "none";
    });
});
