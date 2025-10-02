from flask import Flask, request, jsonify, render_template
import ctypes
import os

# Load C library
lib = ctypes.CDLL(os.path.join(os.path.dirname(__file__), 'supplychain.dll'))

# Create Flask app
app = Flask(__name__)

# Set C function signatures
lib.restockInventory.argtypes = [ctypes.c_char_p, ctypes.c_int]
lib.restockInventory.restype = None
lib.placeOrder.argtypes = [ctypes.c_char_p, ctypes.c_int]
lib.placeOrder.restype = ctypes.c_int
lib.viewInventory.restype = None
lib.get_inventory_buffer.restype = ctypes.c_char_p
lib.processOrders_export.restype = ctypes.c_int
lib.simulateShipment.restype = ctypes.c_int

# Routes
@app.route('/')
def index():
    return render_template('index.html')

@app.route('/staff')
def staff():
    return render_template('staff.html')

@app.route('/restock', methods=['POST'])
def restock():
    data = request.json
    product = data.get('product')
    qty = int(data.get('quantity', 0))
    lib.restockInventory(product.encode('utf-8'), qty)
    return jsonify({'status': 'ok'})

@app.route('/order', methods=['POST'])
def order():
    data = request.json
    product = data.get('product')
    qty = int(data.get('quantity', 0))
    result = lib.placeOrder(product.encode('utf-8'), qty)
    if result == 1:
        return jsonify({'status': 'error', 'message': 'Stack is empty'})
    return jsonify({
        'status': 'ok',
        'details': {
            'product': product,
            'quantity': qty
        }
    })

@app.route('/inventory', methods=['GET'])
def inventory():
    lib.viewInventory()
    inv_str = lib.get_inventory_buffer().decode('utf-8')
    return jsonify({'inventory': inv_str})

@app.route('/process', methods=['POST'])
def process():
    count = lib.processOrders_export()
    # First get current inventory to display what was processed
    lib.viewInventory()
    inv_str = lib.get_inventory_buffer().decode('utf-8')
    return jsonify({
        'processed': count,
        'details': f"Processed {count} orders from the queue to the shipment stack.",
        'inventory': inv_str
    })

@app.route('/ship', methods=['POST'])
def ship():
    count = lib.simulateShipment()
    return jsonify({
        'shipped': count,
        'details': f"Shipped {count} items from the shipment stack."
    })

if __name__ == '__main__':
    app.run(debug=True)
