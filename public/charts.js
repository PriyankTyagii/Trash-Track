document.addEventListener("DOMContentLoaded", async () => {
    let response = await fetch("/bins");
    let bins = await response.json();
    
    new Chart(document.getElementById("wasteChart"), {
        type: "bar",
        data: {
            labels: bins.map(b => b.id),
            datasets: [{ label: "Bin Fill Level", data: bins.map(b => b.level), backgroundColor: "blue" }]
        }
    });
});
