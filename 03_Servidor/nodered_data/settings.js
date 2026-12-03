// Configuracion minima del servidor del brazo robot (todo relativo a esta carpeta)
module.exports = {
    uiPort: process.env.PORT || 1880,
    flowFile: 'flows.json',
    flowFilePretty: true,
    credentialSecret: false,
    logging: { console: { level: "info", metrics: false, audit: false } },
    functionGlobalContext: {},
    editorTheme: { projects: { enabled: false } }
}
