SELECT mi.name, SUM(oi.quantity) AS total_ordered
FROM menu_items mi
JOIN order_items oi ON oi.item_id = mi.id
JOIN orders o ON o.id = oi.order_id
WHERE o.status <> 'cancelled'
GROUP BY mi.id, mi.name
ORDER BY total_ordered DESC
LIMIT 3;