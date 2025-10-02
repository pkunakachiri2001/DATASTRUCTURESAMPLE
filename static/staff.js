// Restock inventory
document.getElementById('restockForm').onsubmit = async function(e) {
    e.preventDefault();
    const data = Object.fromEntries(new FormData(this));
    await fetch('/restock', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify(data)
    });
    document.getElementById('output').innerText = 
        `Restocked ${data.quantity} units of ${data.product}.`;
};

// Display inventory
document.getElementById('viewInventory').onclick = async function() {
    const res = await fetch('/inventory');
    const json = await res.json();
    document.getElementById('inventoryDisplay').innerText = json.inventory;
};

// Process orders
document.getElementById('processOrders').onclick = async function() {
    const res = await fetch('/process', { method: 'POST' });
    const json = await res.json();
    document.getElementById('output').innerText = 
        `Orders processed: ${json.processed}\n${json.details}\n\nUpdated inventory:`;
    document.getElementById('inventoryDisplay').innerText = json.inventory;
};

// Ship items
document.getElementById('shipItems').onclick = async function() {
    const res = await fetch('/ship', { method: 'POST' });
    const json = await res.json();
    document.getElementById('output').innerText = 
        `Items shipped: ${json.shipped}\n${json.details}`;
};
