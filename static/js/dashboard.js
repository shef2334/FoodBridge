// FoodBridge Dashboard JavaScript

const API_BASE = 'http://localhost:8080/api';

// Tab switching
function switchTab(tabName, buttonElement) {
    // Remove active class from all tabs and contents
    document.querySelectorAll('.tab').forEach(tab => tab.classList.remove('active'));
    document.querySelectorAll('.tab-content').forEach(content => content.classList.remove('active'));
    
    // Add active class to clicked tab and corresponding content
    buttonElement.classList.add('active');
    document.getElementById(`${tabName}-tab`).classList.add('active');
}

// Submit restaurant food
async function submitRestaurant(event) {
    event.preventDefault();
    
    const formData = {
        restaurantName: document.getElementById('restaurantName').value,
        foodType: document.getElementById('foodType').value,
        quantity: parseInt(document.getElementById('foodQuantity').value),
        location: document.getElementById('restaurantLocation').value,
        expiryHours: parseFloat(document.getElementById('expiryHours').value)
    };
    
    try {
        const response = await fetch(`${API_BASE}/restaurant/submit`, {
            method: 'POST',
            headers: {
                'Content-Type': 'application/json',
            },
            body: JSON.stringify(formData)
        });
        
        const result = await response.json();
        
        if (response.ok && result.success) {
            alert('Food item submitted successfully!');
            document.getElementById('restaurantForm').reset();
            // Refresh immediately
            setTimeout(refreshDashboard, 500);
        } else {
            alert('Error submitting food item: ' + (result.error || 'Unknown error'));
        }
    } catch (error) {
        console.error('Error:', error);
        alert('Failed to submit food item. Please try again.');
    }
}

// Submit NGO request
async function submitNGORequest(event) {
    event.preventDefault();
    
    const formData = {
        ngoName: document.getElementById('ngoName').value,
        foodType: document.getElementById('requestedFoodType').value,
        quantityNeeded: parseInt(document.getElementById('quantityNeeded').value),
        location: document.getElementById('ngoLocation').value,
        priority: parseInt(document.getElementById('priorityLevel').value)
    };
    
    try {
        const response = await fetch(`${API_BASE}/ngo/request`, {
            method: 'POST',
            headers: {
                'Content-Type': 'application/json',
            },
            body: JSON.stringify(formData)
        });
        
        const result = await response.json();
        
        if (response.ok && result.success) {
            alert('Food request submitted successfully!');
            document.getElementById('ngoForm').reset();
            // Refresh immediately
            setTimeout(refreshDashboard, 500);
        } else {
            alert('Error submitting request: ' + (result.error || 'Unknown error'));
        }
    } catch (error) {
        console.error('Error:', error);
        alert('Failed to submit request. Please try again.');
    }
}

// Run matching algorithm
async function runMatching() {
    try {
        const response = await fetch(`${API_BASE}/matching/run`, {
            method: 'POST'
        });
        
        const result = await response.json();
        
        if (response.ok && result.success) {
            alert(`Matching algorithm completed! ${result.matches_count || 0} matches found.`);
            setTimeout(refreshDashboard, 500);
        } else {
            alert('Error running matching algorithm: ' + (result.error || 'Unknown error'));
        }
    } catch (error) {
        console.error('Error:', error);
        alert('Failed to run matching. Please try again.');
    }
}

// Refresh dashboard data
async function refreshDashboard() {
    try {
        // Fetch stats
        const statsResponse = await fetch(`${API_BASE}/stats`);
        if (statsResponse.ok) {
            const stats = await statsResponse.json();
            document.getElementById('foodQueueCount').textContent = stats.foodQueueCount || 0;
            document.getElementById('ngoRequestCount').textContent = stats.ngoRequestCount || 0;
            document.getElementById('totalMatches').textContent = stats.totalMatches || 0;
            document.getElementById('inventoryCount').textContent = stats.inventoryCount || 0;
        }
        
        // Fetch inventory
        const inventoryResponse = await fetch(`${API_BASE}/inventory`);
        if (inventoryResponse.ok) {
            const inventory = await inventoryResponse.json();
            displayInventory(inventory);
        }
        
        // Fetch matches
        const matchesResponse = await fetch(`${API_BASE}/matches`);
        if (matchesResponse.ok) {
            const matches = await matchesResponse.json();
            displayMatches(matches);
        }
    } catch (error) {
        console.error('Error refreshing dashboard:', error);
    }
}

// Display inventory
function displayInventory(inventory) {
    const container = document.getElementById('inventoryList');
    
    if (!inventory || inventory.length === 0) {
        container.innerHTML = '<div class="empty-state">No inventory items</div>';
        return;
    }
    
    let html = '<div style="display: grid; gap: 10px;">';
    inventory.forEach(item => {
        html += `
            <div class="inventory-item" style="background: #f9f9f9; padding: 15px; border: 1px solid #ddd;">
                <h3 style="margin-bottom: 10px; color: #4a90e2;">${item.food_type || 'Unknown'}</h3>
                <p><strong>Restaurant:</strong> ${item.restaurant_name || 'N/A'}</p>
                <p><strong>Available:</strong> ${item.available_quantity || 0}/${item.original_quantity || 0} units</p>
                <p><strong>Status:</strong> ${item.status || 'unknown'}</p>
            </div>
        `;
    });
    html += '</div>';
    container.innerHTML = html;
}

// Display matches
function displayMatches(matches) {
    const container = document.getElementById('matchesList');
    
    if (!matches || matches.length === 0) {
        container.innerHTML = '<div class="empty-state">No matches yet</div>';
        return;
    }
    
    let html = '<div style="display: grid; gap: 10px;">';
    matches.forEach(match => {
        html += `
            <div style="background: #e8f5e9; padding: 15px; border: 1px solid #4caf50;">
                <h3 style="margin-bottom: 10px; color: #2e7d32;">Match Found!</h3>
                <p><strong>Food:</strong> ${match.food_type || 'Unknown'} from ${match.restaurant_name || 'N/A'}</p>
                <p><strong>NGO:</strong> ${match.ngo_name || 'N/A'}</p>
                <p><strong>Quantity:</strong> ${match.quantity || 0} units</p>
                <p><strong>Location:</strong> ${match.location || 'N/A'}</p>
                <p><strong>Status:</strong> ${match.status || 'unknown'}</p>
            </div>
        `;
    });
    html += '</div>';
    container.innerHTML = html;
}

// Initialize dashboard on load
document.addEventListener('DOMContentLoaded', function() {
    refreshDashboard();
    
    // Auto-refresh every 30 seconds
    setInterval(refreshDashboard, 30000);
});

