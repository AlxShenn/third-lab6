SELECT m.name, c.name AS category, m.price
FROM menu_items m
JOIN categories c ON c.id = m.category_id
WHERE m.available = TRUE
ORDER BY c.name, m.price DESC;