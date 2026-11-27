import cors from 'cors';
import express from 'express';
import mqtt from 'mqtt';

const app = express();

app.use(cors());
app.use(express.json());

const client = mqtt.connect(
    'mqtt://192.168.1.103:1883'
);

client.on('connect', () => {
    console.log('MQTT Connected');
});

app.get('/health', (_request, response) => {
	response.json({ status: 'ok' });
});

app.post('/access/check', (request, response) => {
	const { credential } = request.body as { credential?: unknown };

	console.log('Credential received:', credential);

	response.json({
		allowed: true
	});
});

let command = "NONE";

app.get("/commands", (request, res) => {
    res.json({
        command
    });
});

app.post(
    "/commands/open-door",
    (req, res) => {

        client.publish(
            "door/command",
            "OPEN_DOOR"
        );

        res.json({
            success: true
        });
    }
);

app.post("/command/reset", (req, res) => {
    command = "NONE";

    res.json({ success: true });
});

app.use((_request, response) => {
	response.status(404).json({ error: 'route not found' });
});

export default app;
