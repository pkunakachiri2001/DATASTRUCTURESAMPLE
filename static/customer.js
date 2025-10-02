// Staff access secret code
const secretCode = "panashe";
let keySequence = "";

// Detect secret code only when not typing in form elements
document.addEventListener('keydown', function(e) {
    const targetTag = e.target.tagName.toLowerCase();
    const isFormElement = targetTag === 'input' || targetTag === 'textarea' || 
                          targetTag === 'select' || e.target.isContentEditable;
    
    if (!isFormElement && e.key.length === 1) {
        keySequence += e.key.toLowerCase();
        if (keySequence.length > secretCode.length) {
            keySequence = keySequence.substring(keySequence.length - secretCode.length);
        }
        
        if (keySequence === secretCode) {
            const staffLink = document.getElementById('staffPortalLink');
            staffLink.style.display = 'block';
            staffLink.classList.add('active-link');
            
            // Add notification message
            document.getElementById('output').innerText = "Staff access detected. Click the Staff Portal link above to continue.";
        }
    }
});

// Handle order submission
document.getElementById('orderForm').onsubmit = async function(e) {
    e.preventDefault();
    const data = Object.fromEntries(new FormData(this));
    const res = await fetch('/order', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify(data)
    });
    const json = await res.json();
    document.getElementById('output').innerText = json.status === 'error' 
        ? json.message 
        : `Order placed successfully:\nProduct: ${json.details.product}\nQuantity: ${json.details.quantity}\n\nThank you for your order!`;
};

// Display current inventory
document.getElementById('viewInventory').onclick = async function() {
    const res = await fetch('/inventory');
    const json = await res.json();
    document.getElementById('inventoryDisplay').innerText = json.inventory;
};
