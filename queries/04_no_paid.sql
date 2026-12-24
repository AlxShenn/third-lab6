SELECT cl.name, cl.phone
FROM clients cl
WHERE cl.id NOT IN (
  SELECT client_id FROM orders WHERE status = 'paid'
) ORDER BY cl.name;