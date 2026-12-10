# Huganas Inventory and Sales System: Tablet Prototype

A clickable, high-fidelity prototype of a point-of-sale and inventory system for Huganas Cafe and Resort in Murcia, Negros Occidental. It is designed for a cashier tablet on the counter (one fixed 1194 × 834 screen) and runs on the cafe's local network, so sales continue when the internet is down.

**Stack:** HTML, CSS and vanilla JavaScript in a single file, with no framework or build step.

## Screens

| Screen | What it shows |
| --- | --- |
| Login | Staff sign-in for accounts set up by the Owner or Assistant Manager |
| Dashboard | Today's sales, open orders, low-stock alerts, pending deliveries, sales by hour |
| Order entry | Menu by category (coffee, non-coffee, meals, snacks, store items), sold-out items, order notes, dine-in / cottage / store orders |
| Payment | Senior citizen and PWD discounts (20%, with ID number), cash with change, GCash and Maya with reference number, printed receipt preview |
| Inventory | Stock levels against reorder levels, filters for low stock, out of stock and expiring items |
| Purchasing | Suggested reorder list, purchase order approval, recording partial and full deliveries |
| Reports | Daily sales summary with cash reconciliation, sales by product, stock status, low-stock list, purchasing, wastage and adjustments, monthly summary |

Every screen is interactive: adding items updates the order total, discounts and payment methods recalculate the receipt, and approving or receiving purchase orders changes their status.

## Running it

Download `index.html` and open it in any modern browser. Use the buttons along the top to jump between screens.

All names, prices, stock levels, orders and login details in the prototype are sample data for demonstration only.
