// Configuracion minima del servidor del brazo robot (todo relativo a esta carpeta)
const path = require('path');

module.exports = {
    uiPort: process.env.PORT || 1880,
    flowFile: 'flows.json',
    flowFilePretty: true,
    credentialSecret: false,
    logging: { console: { level: "info", metrics: false, audit: false } },
    // v4: la pestaña "Rutinas" guarda/lee rutinas_propias.csv (en esta misma carpeta) desde un nodo function
    functionGlobalContext: {
        fs: require('fs'),
        rutinasCsv: path.join(__dirname, 'rutinas_propias.csv')
    },
    editorTheme: { projects: { enabled: false } }
}
