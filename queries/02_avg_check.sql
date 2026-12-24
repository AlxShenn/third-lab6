SELECT cl.name, COUNT(o.id) AS orders_count,
       COALESCE(SUM(oi.quantity * mi.price), 0) AS total_spent,
       COALESCE(AVG(oi.quantity * mi.price), 0) AS avg_check
FROM clients cl
LEFT JOIN orders o ON o.client_id = cl.id AND o.status = 'paid'
LEFT JOIN order_items oi ON oi.order_id = o.id
LEFT JOIN menu_items mi ON mi.id = oi.item_id
GROUP BY cl.id, cl.name
ORDER BY total_spent DESC;