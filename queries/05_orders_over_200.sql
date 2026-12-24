SELECT o.id, cl.name, o.status,
       SUM(oi.quantity * mi.price) AS total
FROM orders o
JOIN clients cl ON cl.id = o.client_id
JOIN order_items oi ON oi.order_id = o.id
JOIN menu_items mi ON mi.id = oi.item_id
GROUP BY o.id, cl.name, o.status
HAVING SUM(oi.quantity * mi.price) > 200
ORDER BY total DESC;